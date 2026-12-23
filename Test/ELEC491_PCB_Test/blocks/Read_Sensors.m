function [meas, raw] = Read_Sensors(adc2, adc3)
%#codegen
% ADC counts -> real units for the Y axis.
%   meas = [coil current A; IPROPI current A; coil temp C; driver temp C]
%   raw  = [I counts; I zero; IPROPI counts; coil NTC counts; driver NTC counts]
persistent total n zero
if isempty(n)
    total = 0;  n = 0;  zero = 2048;
end
Iraw    = double(adc2(1));                      % PA4  INA240, 1.65 V = 0 A, 0.2 V/A
coilNtc = double(adc2(2));                      % PC1  NTC on J1001
iprop   = double(adc2(4));                      % PB2  DRV8262 IPROPI, 0.509 V/A
drvNtc  = double(adc3(1));                      % PB13 NTC next to the driver

if n < 500                                      % first 0.5 s: driver asleep, learn 0 A
    total = total + Iraw;
    n = n + 1;
    if n == 500
        zero = total / 500;
    end
end
volt = 3.3 / 4095;
meas = single([(Iraw - zero) * volt / 0.2
               iprop * volt / 0.509
               ntc(coilNtc, 3988)
               ntc(drvNtc, 3940)]);
raw = uint16([Iraw; round(zero); iprop; coilNtc; drvNtc]);
end

function T = ntc(c, beta)
% 10k NTC to GND, 10k to 3.3 V. Not plugged in: -99. Shorted: 199.
if c > 4055
    T = -99;
elseif c < 40
    T = 199;
else
    T = 1 / (1/298.15 + log(c / (4095 - c)) / beta) - 273.15;
end
end
