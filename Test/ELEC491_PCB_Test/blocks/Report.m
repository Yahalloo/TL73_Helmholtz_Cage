function [bytes, len] = Report(meas, raw, info, msg, mag)
%#codegen
% Readable text to the PC: two lines every 0.5 s, and a "> ..." line for
% each command or automatic stop. Lines are at least 10 ms apart.
persistent tick gap pend want hello
if isempty(tick)
    tick = 0;  gap = 0;  pend = uint8(0);  want = [false false];  hello = true;
end
if msg ~= 0 && (pend < 20 || msg >= 20)
    pend = msg;                                 % a stop reason is never overwritten
end
if tick == 0,   want(1) = true; end
if tick == 250, want(2) = true; end
tick = mod(tick + 1, 500);

b = zeros(1, 96, 'uint8');
n = 0;
if gap > 0
    gap = gap - 1;
elseif hello
    hello = false;
    [b, n] = str(b, n, '> PCB test, Y axis. Commands: L F1 F0 E1 E0 D10 I0.5 S');
elseif pend ~= 0
    [b, n] = message(b, n, pend);
    pend = uint8(0);
elseif want(1)
    want(1) = false;
    if info(1) == 0 && info(2) ~= 0, [b, n] = str(b, n, 'TRIP');
    elseif info(1) == 0,             [b, n] = str(b, n, 'OFF ');
    elseif info(1) == 2,             [b, n] = str(b, n, 'ON  ');
    else,                            [b, n] = str(b, n, '... ');
    end
    [b, n] = str(b, n, ' duty=');       [b, n] = num(b, n, info(3), 1);
    [b, n] = str(b, n, '% I=');         [b, n] = num(b, n, meas(1), 3);
    [b, n] = str(b, n, 'A IPROPI=');    [b, n] = num(b, n, meas(2), 3);
    [b, n] = str(b, n, 'A coil=');      [b, n] = temp(b, n, meas(3));
    [b, n] = str(b, n, ' drv=');        [b, n] = temp(b, n, meas(4));
    if info(4) ~= 0, [b, n] = str(b, n, ' nFAULT=ok');
    else,            [b, n] = str(b, n, ' nFAULT=LOW'); end
    if info(5) ~= 0, [b, n] = str(b, n, ' sw=closed');
    else,            [b, n] = str(b, n, ' sw=OPEN'); end
elseif want(2)
    want(2) = false;
    if mag(4) == 0
        [b, n] = str(b, n, '     B=');  [b, n] = num(b, n, mag(1), 1);
        [b, n] = str(b, n, ',');        [b, n] = num(b, n, mag(2), 1);
        [b, n] = str(b, n, ',');        [b, n] = num(b, n, mag(3), 1);
        [b, n] = str(b, n, 'uT');
    else
        [b, n] = str(b, n, '     B=FAILED(');  [b, n] = whole(b, n, mag(4));
        [b, n] = str(b, n, ')');
    end
    [b, n] = str(b, n, ' raw I=');      [b, n] = whole(b, n, raw(1));
    [b, n] = str(b, n, ' zero=');       [b, n] = whole(b, n, raw(2));
    [b, n] = str(b, n, ' ipropi=');     [b, n] = whole(b, n, raw(3));
    [b, n] = str(b, n, ' coil=');       [b, n] = whole(b, n, raw(4));
    [b, n] = str(b, n, ' drv=');        [b, n] = whole(b, n, raw(5));
end
if n > 0
    n = min(n, 94);
    b(n + 1) = uint8(13);  b(n + 2) = uint8(10);
    n = n + 2;
    gap = 10;
end
bytes = b(:);
len = uint16(n);
end

function [b, n] = message(b, n, m)
switch m
    case 1,  [b, n] = str(b, n, '> driver ON, 0 V on the coil. Now D or I.');
    case 2,  [b, n] = str(b, n, '> STOP, driver off');
    case 3,  [b, n] = str(b, n, '> duty set');
    case 4,  [b, n] = str(b, n, '> current set');
    case 5,  [b, n] = str(b, n, '> lamp test: yellow, green, red, buzzer, fan');
    case 6,  [b, n] = str(b, n, '> fan on');
    case 7,  [b, n] = str(b, n, '> fan off');
    case 10, [b, n] = str(b, n, '> REFUSED: stop switch (J204) is open');
    case 11, [b, n] = str(b, n, '> REFUSED: send E1 first');
    case 12, [b, n] = str(b, n, '> REFUSED: above the limit in Test_Control');
    case 14, [b, n] = str(b, n, '> REFUSED: send S first');
    case 20, [b, n] = str(b, n, '> TRIP: driver fault (nFAULT low)');
    case 21, [b, n] = str(b, n, '> TRIP: stop switch opened');
    case 22, [b, n] = str(b, n, '> TRIP: over-current (INA240)');
    case 23, [b, n] = str(b, n, '> TRIP: over-current (IPROPI)');
    case 24, [b, n] = str(b, n, '> TRIP: driver too hot, or its NTC is shorted');
    case 25, [b, n] = str(b, n, '> TRIP: coil too hot, or its NTC is shorted');
    case 26, [b, n] = str(b, n, '> TRIP: 2 minutes without a command');
    otherwise, [b, n] = str(b, n, '> not understood. Use L F1 F0 E1 E0 D10 I0.5 S');
end
end

function [b, n] = str(b, n, s)
for k = 1:numel(s)
    if n < 96
        n = n + 1;
        b(n) = uint8(s(k));
    end
end
end

function [b, n] = temp(b, n, T)
if T < -90
    [b, n] = str(b, n, 'none');
elseif T > 190
    [b, n] = str(b, n, 'SHORT');
else
    [b, n] = num(b, n, T, 1);
    [b, n] = str(b, n, 'C');
end
end

function [b, n] = num(b, n, x, dec)             % signed number with dec decimals
if x < 0, [b, n] = str(b, n, '-'); else, [b, n] = str(b, n, '+'); end
s = 10^dec;
q = min(round(abs(double(x)) * s), 9999999);
[b, n] = whole(b, n, floor(q / s));
[b, n] = str(b, n, '.');
r = mod(q, s);
for k = dec-1:-1:0
    d = floor(r / 10^k);
    r = r - d * 10^k;
    if n < 96, n = n + 1; b(n) = uint8(48 + d); end
end
end

function [b, n] = whole(b, n, x)                % whole number, no leading zeros
q = double(x);
show = false;
for k = 6:-1:0
    d = floor(q / 10^k);
    q = q - d * 10^k;
    show = show || d > 0 || k == 0;
    if show && n < 96
        n = n + 1;
        b(n) = uint8(48 + d);
    end
end
end
