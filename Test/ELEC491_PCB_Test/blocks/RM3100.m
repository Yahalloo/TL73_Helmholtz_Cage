function mag = RM3100(raw, status)
%#codegen
% 9 bytes -> [Bx; By; Bz] in uT and the I2C status (0 = ok, 255 = only zeros).
mag = zeros(4, 1, 'single');
for k = 1:3
    v = double(raw(3*k-2)) * 65536 + double(raw(3*k-1)) * 256 + double(raw(3*k));
    if v >= 8388608
        v = v - 16777216;                       % negative number
    end
    mag(k) = single(v / 75);
end
mag(4) = single(status);
if status == 0 && ~any(raw)
    mag(4) = single(255);
end
end
