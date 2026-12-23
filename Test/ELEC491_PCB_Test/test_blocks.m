function ok = test_blocks()
%TEST_BLOCKS  Runs the block code on the PC with a simulated Y coil. No board needed.
root = fileparts(mfilename('fullpath'));
addpath(fullfile(root, 'blocks'));
clean = onCleanup(@() rmpath(fullfile(root, 'blocks')));
ok = true;
base = struct('sw', 1, 'nf', 1, 'vs', 48, 'sign', 1, 'gain', 1, 'cn', 2100, 'dn', 2000);

s = sim(base, {600 'E1'; 700 'D10'; 1500 'D-10'; 2300 'S'}, 2600);
c('D10 gives about +0.49 A',         abs(s.I(1400) - 4.8/9.76) < 0.03);
c('D-10 gives about -0.49 A',        abs(s.I(2200) + 4.8/9.76) < 0.03);
c('S: driver asleep, inputs low',    s.en(2350) == 0 && s.A(2350) == 0 && s.B(2350) == 0);
c('S: outputs braked for 20 ms',     s.en(2310) == 1 && s.A(2310) == 100 && s.B(2310) == 100);
c('INA240 reading matches the coil', abs(s.Im(1400) - s.I(1400)) < 0.01);
c('driver asleep before E1',         all(s.en(1:599) == 0) && all(s.A(1:599) == 0));

s = sim(base, {600 'E1'; 700 'I0.5'; 2500 'i -0.8'}, 5000);
c('I0.5 settles at 0.500 A',         abs(s.I(2450) - 0.5) < 0.01);
c('I-0.8 settles at -0.800 A',       abs(s.I(4900) + 0.8) < 0.01);
c('current overshoot below 10 %',    max(s.I(700:2450)) < 0.55 && min(s.I) > -0.88);

b = base; b.sign = -1;  s = sim(b, {600 'E1'; 700 'I0.5'}, 3000);
c('reversed sensor: held to 30 % duty, under 1.6 A', max(abs(s.I)) < 1.6 && max(abs(s.duty)) <= 30.001);
b = base; b.gain = 0;   s = sim(b, {600 'E1'; 700 'I0.5'}, 3000);
c('dead sensor: held to 30 % duty, under 1.6 A',     max(abs(s.I)) < 1.6 && max(abs(s.duty)) <= 30.001);

s = sim(base, {600 'D10'; 700 'E1'; 800 'D31'; 900 'I1.1'; 1000 'X5'; 1100 'D'; 1200 'L'}, 1300);
c('refused: D before E1, D31, I1.1; X5 and D not understood', ...
    isequal(s.msg([600 800 900 1000 1100 1200])', [11 12 12 13 13 14]) && all(s.duty == 0));
b = base; b.sw = 0;     s = sim(b, {600 'E1'}, 700);
c('refused: E1 with the stop switch open', s.msg(600) == 10 && all(s.en == 0));

trips = {'sw', 0, 21; 'nf', 0, 20; 'cn', 4090, 0; 'cn', 900, 25; 'dn', 300, 24};
names = {'stop switch', 'nFAULT', 'coil NTC unplugged is allowed', 'coil hot', 'driver hot'};
for k = 1:size(trips, 1)
    b = base; b.late = {1200, trips{k, 1}, trips{k, 2}};
    s = sim(b, {600 'E1'; 700 'D10'}, 1500);
    if trips{k, 3} == 0
        c(names{k}, s.en(1500) == 1);
    else
        c(['trip: ' names{k}], any(s.msg == trips{k, 3}) && s.en(1500) == 0 && s.led(3, 1500) == 1);
    end
end
b = base; b.vs = 120;   s = sim(b, {600 'E1'; 700 'D30'}, 1500);
c('trip: over-current above 2 A', any(s.msg == 22 | s.msg == 23) && max(s.I) < 2.2 && s.en(1500) == 0);
s = sim(base, {600 'E1'; 700 'D5'}, 121000);
c('auto-off after 2 minutes', s.msg(120701) == 26 && s.en(end) == 0);
s = sim(base, {600 'L'}, 8000);
c('lamp test: each output once, driver stays asleep', all(s.en == 0) && s.led(1, 1000) && s.led(2, 2000) ...
    && s.led(3, 3000) && s.buz(3700) && s.fan(5000) && ~s.fan(7900));
clear RM3100
m1 = RM3100(uint8([0 14 166  255 241 90  0 0 0]), 0);
c('RM3100 bytes: +50.0, -50.0, 0 uT', all(abs(m1 - single([50; -50; 0; 0])) < 0.02));
m2 = RM3100(zeros(1, 9, 'uint8'), 3);  m3 = RM3100(zeros(1, 9, 'uint8'), 0);
c('RM3100 failures are flagged', m2(4) == 3 && m3(4) == 255);

b = base; b.show = true;
s = sim(b, {600 'E1'; 1100 'D10'; 2100 'S'}, 2600);
c('text lines fit (96 bytes) and never overlap', all(s.len <= 96) && min(diff(find(s.len > 0))) >= 10);
if ok, disp('Overall: PASS'); else, disp('Overall: FAIL'); end

    function c(name, pass)
        w = {'FAIL', 'PASS'};
        fprintf('  [%s] %s\n', w{1 + logical(pass)}, name);
        ok = ok && logical(pass);
    end
end

function s = sim(p, cmds, N)
clear Test_Command Read_Sensors Test_Control Report
R = 9.76;  L = 20.3e-3;  i = 0;  duty = 0;
s = struct('I', zeros(N,1), 'Im', zeros(N,1), 'duty', zeros(N,1), 'en', zeros(N,1), 'A', zeros(N,1), ...
    'B', zeros(N,1), 'msg', zeros(N,1), 'led', zeros(3,N), 'fan', zeros(N,1), 'buz', zeros(N,1), 'len', zeros(N,1));
mag = single([12.3; 45.6; -30.1; 0]);
for k = 1:N
    if isfield(p, 'late') && k == p.late{1}, p.(p.late{2}) = p.late{3}; end
    v = duty / 100 * p.vs;
    i = v/R + (i - v/R) * exp(-1e-3 * R / L);             % coil over one 1 ms step
    ina = 2051 + p.sign * p.gain * i * 0.2 * 4095/3.3;    % 3 counts of offset on purpose
    ipr = p.gain * abs(i) * 0.509 * 4095/3.3;
    clip = @(x) uint16(min(max(round(x), 0), 4095));
    rx = zeros(32, 1, 'uint8');  n = 0;
    j = find([cmds{:, 1}] == k);
    if ~isempty(j), tx = [uint8(cmds{j, 2}) 13 10]; n = numel(tx); rx(1:n) = tx; end
    [cmd, val] = Test_Command(rx, uint16(n));
    [meas, raw] = Read_Sensors([clip(ina); p.cn; 2048; clip(ipr)], uint16([p.dn; 2048]));
    [B, A, en, led, fan, buz, info, msg] = Test_Control(cmd, val, meas, p.nf, p.sw);
    [bytes, len] = Report(meas, raw, info, msg, mag);
    if isfield(p, 'show') && len > 0, fprintf('%s', char(bytes(1:len))); end
    duty = double(A - B) * double(en) * double(p.sw ~= 0);
    s.I(k) = i;  s.Im(k) = meas(1);  s.duty(k) = info(3);  s.en(k) = en;  s.A(k) = A;  s.B(k) = B;
    s.msg(k) = msg;  s.led(:, k) = led;  s.fan(k) = fan;  s.buz(k) = buz;  s.len(k) = len;
end
end
