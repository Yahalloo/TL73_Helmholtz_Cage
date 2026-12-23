function [B_IN1, A_IN2, en, led, fan, buzzer, info, msg] = Test_Control(cmd, val, meas, nFault, sw)
%#codegen
% Runs the Y driver from the typed commands, every 1 ms.
% PWM: one input stays high, the other pulses low (the coil sees duty * supply).

% ---- limits you may want to change ------------------------------------
Vsupply = 48;       % supply voltage [V], used only by the current mode
Dmax    = 30;       % largest duty [%], in both modes
Imax    = 1.0;      % largest current command [A]
Itrip   = 2.0;      % over-current stop [A]
TcoilMax = 45;      % coil temperature stop [C]
TdrvMax  = 90;      % driver temperature stop [C]
AutoOff  = 120000;  % stop after this many ms without a command (2 min)
Kp = 1.3;           % current loop: L*2*pi*10 and R*2*pi*10 (slow and gentle)
Ki = 610;
% ------------------------------------------------------------------------
OFF = 0; ARM = 1; ON = 2; STOP = 3;             % phases
persistent phase t trip dset duty mode iset iref integ fanOn panel quiet beep bad
if isempty(phase)
    phase = 0; t = 0; trip = 0; dset = 0; duty = 0; mode = 0; iset = 0; iref = 0;
    integ = 0; fanOn = false; panel = 0; quiet = 0; beep = 0; bad = zeros(4, 1);
end
msg = uint8(0);
v  = double(val);
I  = double(meas(1));
Ip = double(meas(2));
running = (phase == ARM || phase == ON);

% ---- 1. commands --------------------------------------------------------
quiet = quiet + 1;
if cmd ~= 0
    quiet = 0;
end
switch cmd
    case uint8('S')
        if running, phase = STOP; t = 0; end
        panel = 0;
        msg = uint8(2);
    case uint8('E')
        if v == 0
            if running, phase = STOP; t = 0; end
            msg = uint8(2);
        elseif v ~= 1
            msg = uint8(13);
        elseif sw == 0
            msg = uint8(10);
        else
            if phase == OFF
                phase = ARM; t = 0; trip = 0; panel = 0;
                mode = 0; dset = 0; duty = 0; iset = 0; iref = 0; integ = 0;
                bad = zeros(4, 1);
            end
            msg = uint8(1);
        end
    case uint8('D')
        if phase ~= ON
            msg = uint8(11);
        elseif abs(v) > Dmax
            msg = uint8(12);
        else
            mode = 0; dset = v;
            msg = uint8(3);
        end
    case uint8('I')
        if phase ~= ON
            msg = uint8(11);
        elseif abs(v) > Imax
            msg = uint8(12);
        else
            if mode == 0                        % take over from the present duty
                iref = I;
                integ = duty / 100 * Vsupply;
            end
            mode = 1; iset = v;
            msg = uint8(4);
        end
    case uint8('F')
        if v == 0 || v == 1
            fanOn = (v == 1);
            msg = uint8(7 - v);                 % 6 = on, 7 = off
        else
            msg = uint8(13);
        end
    case uint8('L')
        if phase == OFF
            panel = 1;
            msg = uint8(5);
        else
            msg = uint8(14);
        end
    case uint8('?')
        msg = uint8(13);
end

% ---- 2. automatic stops (signals must be bad for 2 ms) ------------------
if phase == ARM || phase == ON
    awake = ~(phase == ARM && t < 4);           % ignore nFAULT while the driver wakes
    bad(1) = (bad(1) + 1) * double(nFault == 0 && awake);
    bad(2) = (bad(2) + 1) * double(sw == 0);
    bad(3) = (bad(3) + 1) * double(abs(I) > Itrip);
    bad(4) = (bad(4) + 1) * double(Ip > Itrip);
    why = 0;
    if     bad(2) >= 2,             why = 21;
    elseif bad(1) >= 2,             why = 20;
    elseif bad(3) >= 2,             why = 22;
    elseif bad(4) >= 2,             why = 23;
    elseif meas(4) > TdrvMax,       why = 24;
    elseif meas(3) > TcoilMax,      why = 25;
    elseif quiet > AutoOff,         why = 26;
    end
    if why ~= 0
        trip = why;  msg = uint8(why);  beep = 150;
        phase = STOP;  t = 0;
    end
end

% ---- 3. driver phases and duty ------------------------------------------
en = uint8(0);  A = 0;  B = 0;                  % OFF: driver asleep, inputs low
switch phase
    case ARM                                    % driver wakes (<= 1 ms), 0 V on the coil
        en = uint8(1);  A = 100;  B = 100;
        t = t + 1;
        if t >= 6, phase = ON; end
    case ON
        en = uint8(1);
        if mode == 0                            % open loop: ramp 100 %/s
            duty = duty + min(max(dset - duty, -0.1), 0.1);
        else                                    % closed loop: ramp 2 A/s, PI
            iref = iref + min(max(iset - iref, -0.002), 0.002);
            e = iref - I;
            vmax = Dmax / 100 * Vsupply;
            integ = min(max(integ + Ki * 0.001 * e, -vmax), vmax);
            u = min(max(Kp * e + integ, -vmax), vmax);
            duty = u / Vsupply * 100;
        end
        if duty >= 0
            A = 100;         B = 100 - duty;
        else
            A = 100 + duty;  B = 100;
        end
    case STOP                                   % 0 V for 20 ms, the current dies out, then sleep
        en = uint8(1);  A = 100;  B = 100;
        duty = 0;
        t = t + 1;
        if t >= 20, phase = OFF; end
end
A_IN2 = single(A);
B_IN1 = single(B);

% ---- 4. LEDs, buzzer, fan -----------------------------------------------
led = uint8([phase == OFF && trip == 0; phase == ARM || phase == ON; trip ~= 0]);   % yellow, green, red
buzzer = uint8(beep > 0);
beep = max(beep - 1, 0);
fan = uint8(fanOn || (meas(4) > 45 && meas(4) < 150));
if panel > 0                                    % lamp test, one thing at a time
    led = uint8([panel <= 1000; panel > 1000 && panel <= 2000; panel > 2000 && panel <= 3000]);
    buzzer = uint8(panel > 3000 && panel <= 3300);
    fan = uint8(panel > 4000);
    panel = panel + 1;
    if panel > 7000, panel = 0; end
end
info = single([phase; trip; duty; double(nFault ~= 0); double(sw ~= 0)]);
end
