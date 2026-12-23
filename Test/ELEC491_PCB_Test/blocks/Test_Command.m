function [cmd, val] = Test_Command(rx, n)
%#codegen
% Text from the PC -> one command letter and its number (cmd = 0: nothing new).
%   L      lamp test: yellow, green, red LED, buzzer, fan
%   F1 F0  fan on / off
%   E1     wake the Y driver (0 V on the coil)      E0  same as S
%   D10    duty in percent, open loop, sign = direction
%   I0.5   current in ampere, closed loop, sign = direction
%   S      STOP. Works at once, without Enter.
persistent buf cnt
if isempty(cnt)
    buf = zeros(1, 16, 'uint8');
    cnt = 0;
end
cmd = uint8(0);
val = single(0);
for i = 1:min(double(n), numel(rx))
    b = uint8(rx(i));
    if b >= 97 && b <= 122
        b = b - uint8(32);                      % lower -> upper case
    end
    if b == uint8('S')
        cmd = uint8('S');  val = single(0);     % stop wins over everything
        cnt = 0;
    elseif b == 10 || b == 13                   % Enter (CR, LF or both)
        if cnt > 0 && cmd ~= uint8('S')
            [cmd, val] = decode(buf, cnt);
        end
        cnt = 0;
    elseif b == 8 || b == 127                   % backspace
        cnt = max(cnt - 1, 0);
    elseif b > 32 && cnt < 16                   % spaces are ignored
        cnt = cnt + 1;
        buf(cnt) = b;
    end
end
end

function [c, v] = decode(buf, n)
c = buf(1);
v = single(0);
if c == uint8('L')
    if n > 1, c = uint8('?'); end
    return
end
if ~(c == uint8('F') || c == uint8('E') || c == uint8('D') || c == uint8('I'))
    c = uint8('?');
    return
end
sgn = 1;  p = 2;  x = 0;  scale = 0;  digits = 0;
if n >= 2 && (buf(2) == uint8('-') || buf(2) == uint8('+'))
    if buf(2) == uint8('-'), sgn = -1; end
    p = 3;
end
for k = p:n
    if buf(k) >= 48 && buf(k) <= 57
        d = double(buf(k)) - 48;
        digits = digits + 1;
        if scale == 0
            x = 10 * x + d;
        else
            x = x + d * scale;
            scale = scale / 10;
        end
    elseif buf(k) == uint8('.') && scale == 0
        scale = 0.1;
    else
        c = uint8('?');
        return
    end
end
if digits == 0
    c = uint8('?');
else
    v = single(sgn * x);
end
end
