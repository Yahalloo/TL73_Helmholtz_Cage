function make_pcb_test_y()
%MAKE_PCB_TEST_Y  Draws pcb_test_y.slx from the code in blocks/.
%   Only needed to start again from scratch: it REPLACES the .slx, so do not
%   run it after editing the model by hand. Building does not need it.
root = fileparts(mfilename('fullpath'));
m = 'pcb_test_y';
file = fullfile(root, [m '.slx']);
if bdIsLoaded(m), close_system(m, 0); end
if exist(file, 'file'), delete(file); end
load_system('simulink');
load_system('stm32g4xxblockslib');
new_system(m);
set_param(m, 'SolverType', 'Fixed-step', 'Solver', 'FixedStepDiscrete', 'FixedStep', '1e-3', ...
    'StopTime', 'inf', 'EnableMultiTasking', 'on', 'DefaultParameterBehavior', 'Inlined');
lib = 'stm32g4xxblockslib/';

area(m, 'Inputs',                       [20 60 270 640]);
area(m, 'Test logic  (every 1 ms)',     [290 60 960 640]);
area(m, 'Outputs',                      [980 60 1260 640]);
area(m, 'Magnetometer (every 100 ms)',  [20 660 640 860]);
area(m, 'Text to the PC',               [660 660 1260 860]);
note(m, ['PCB V2.0 test, Y axis only.  Type commands in a serial terminal (115200 baud):  ' ...
    'L  F1  F0  E1  D10  I0.5  S     (see PCB_TEST_CHECKLIST.md)'], [20 20 1260 45], 13);

% ---- test logic
cmd = code(m, 'Test_Command', [340 90 480 298], root);
sen = code(m, 'Read_Sensors', [340 325 480 425], root);
ctl = code(m, 'Test_Control', [700 90 880 610], root);
% ---- inputs
rx = put(m, 'LPUART1 Read', [lib 'UART//USART Read'], [60 90 190 298], 'UARTModule', 'LPUART1', ...
    'DataType', 'uint8', 'DataLength', '32', 'BlockingMode', 'off', 'OutputLength', 'on', ...
    'OutputStatus', 'off', 'SampleTime', '0.001');
a2 = put(m, 'ADC2: I PA4, coil NTC PC1, (PC5), IPROPI PB2', [lib 'Analog to Digital Converter'], ...
    [60 0 190 40], 'ADCModule', 'ADC2', 'ConversionGroup', 'Injected', 'TriggerMode', 'Trigger and read', ...
    'NumberOfConversions', '4', 'SampleTime', '0.001');
a3 = put(m, 'ADC3: driver NTC PB13, (PB1)', [lib 'Analog to Digital Converter'], ...
    [60 0 190 40], 'ADCModule', 'ADC3', 'ConversionGroup', 'Injected', 'TriggerMode', 'Trigger and read', ...
    'NumberOfConversions', '2', 'SampleTime', '0.001');
nf = put(m, 'nFAULT_Y PB15 (0 = fault)', [lib 'Digital Port Read'], [60 0 190 34], ...
    'PortName', 'GPIOB', 'PinNumber', '15', 'IOAsArray', 'off', 'SampleTime', '0.001');
sw = put(m, 'Stop switch PB5 (1 = closed)', [lib 'Digital Port Read'], [60 0 190 34], ...
    'PortName', 'GPIOB', 'PinNumber', '5', 'IOAsArray', 'off', 'SampleTime', '0.001');
level(rx, 'Outport', 1, cmd, 'Inport', 1);   wire(m, rx, 1, cmd, 1);   wire(m, rx, 2, cmd, 2);
level(a2, 'Outport', 1, sen, 'Inport', 1);   shift(a2, -9);            bend(m, a2, 1, sen, 1, 285);
level(a3, 'Outport', 1, sen, 'Inport', 2);   shift(a3, 9);             bend(m, a3, 1, sen, 2, 285);
wire(m, cmd, 1, ctl, 1);
wire(m, cmd, 2, ctl, 2);
wire(m, sen, 1, ctl, 3);
level(nf, 'Outport', 1, ctl, 'Inport', 4);   wire(m, nf, 1, ctl, 4);
level(sw, 'Outport', 1, ctl, 'Inport', 5);   wire(m, sw, 1, ctl, 5);
% ---- outputs
pw = put(m, 'PWM Y: TIM1 CH1 PA8 (IN1), CH3 PA10 (IN2)', [lib 'PWM Output'], [1060 90 1190 220], ...
    'TimerModule', 'TIM1', 'DutycycleUnits', 'Percentage', 'SampleTime', '-1', ...
    'EnableChannel1', 'on', 'EnableChannel2', 'off', 'EnableChannel3', 'on', 'EnableChannel4', 'off');
wire(m, ctl, 1, pw, 1);
wire(m, ctl, 2, pw, 2);
dm = put(m, 'led', 'simulink/Signal Routing/Demux', [1000 0 1005 50], 'Outputs', '3', ...
    'DisplayOption', 'bar', 'ShowName', 'off');
outs = {'DRV_EN_Y PC11',       'GPIOC', '11'
        'LED yellow PC9',      'GPIOC', '9'
        'LED green PC8',       'GPIOC', '8'
        'LED red PB9',         'GPIOB', '9'
        'Fan PB6',             'GPIOB', '6'
        'Buzzer PA12',         'GPIOA', '12'};
h = zeros(1, 6);
for k = 1:6
    y = 237 + 54 * (k - 1);
    h(k) = put(m, outs{k, 1}, [lib 'Digital Port Write'], [1060 y 1190 y + 30], ...
        'PortName', outs{k, 2}, 'PinNumber', outs{k, 3}, 'IOAsArray', 'off');
end
wire(m, ctl, 3, h(1), 1);
level(dm, 'Inport', 1, ctl, 'Outport', 4);
wire(m, ctl, 4, dm, 1);
for k = 1:3, bend(m, dm, k, h(k + 1), 1, 1050 - 10 * k); end
bend(m, ctl, 5, h(5), 1, 975);
bend(m, ctl, 6, h(6), 1, 965);
% ---- magnetometer: read the last result, then start the next measurement
rm = code(m, 'RM3100', [300 700 420 760], root);
rd = put(m, 'RM3100 read 0x24', [lib 'I2C Controller Read'], [70 700 200 760], 'I2CModule', 'I2C1', ...
    'PeripheralAddress', 'hex2dec(''21'')', 'RegisterAddress', 'hex2dec(''24'')', 'DataType', 'uint8', ...
    'DataLength', '9', 'OutputStatus', 'on', 'Timeout', '0.005', 'SampleTime', '0.1', 'Priority', '1');
wr = put(m, 'RM3100 start (0x00 = 0x70)', [lib 'I2C Controller Write'], [230 785 360 840], 'I2CModule', 'I2C1', ...
    'PeripheralAddress', 'hex2dec(''21'')', 'RegisterAddress', '0', 'DataType', 'uint8', ...
    'OutputStatus', 'off', 'Timeout', '0.005', 'Priority', '2');
c = put(m, 'start XYZ', 'simulink/Sources/Constant', [70 0 140 26], 'Value', 'uint8(112)', ...
    'SampleTime', '0.1', 'ShowName', 'off');
level(c, 'Outport', 1, wr, 'Inport', 1);
level(rd, 'Outport', 1, rm, 'Inport', 1);
wire(m, rd, 1, rm, 1);  wire(m, rd, 2, rm, 2);  wire(m, c, 1, wr, 1);
rt = put(m, 'RT', 'simulink/Signal Attributes/Rate Transition', [470 0 510 30], ...
    'OutPortSampleTime', '0.001', 'ShowName', 'off');
level(rt, 'Inport', 1, rm, 'Outport', 1);
wire(m, rm, 1, rt, 1);
% ---- report
rp = code(m, 'Report', [840 690 980 840], root);
tx = put(m, 'LPUART1 Write', [lib 'UART//USART Write'], [1060 690 1190 840], 'UARTModule', 'LPUART1', ...
    'LengthOfDataToSend', 'on', 'BlockingMode', 'off');
wire(m, rp, 1, tx, 1);
wire(m, rp, 2, tx, 2);
tag(m, 'Goto', 'meas', sen, 1, 540, [0 -45]);
tag(m, 'Goto', 'raw',  sen, 2, 540, [0 0]);
tag(m, 'Goto', 'info', ctl, 7, 905, [0 0]);
tag(m, 'Goto', 'msg',  ctl, 8, 905, [0 0]);
tag(m, 'Goto', 'mag',  rt,  1, 550, [0 0]);
names = {'meas', 'raw', 'info', 'msg', 'mag'};
for k = 1:5, tag(m, 'From', names{k}, rp, k, 720, [0 0]); end

% ---- target
set_param(m, 'HardwareBoard', 'STM32G4xx Based');
cs = getActiveConfigSet(m);
codertarget.data.setParameterValue(cs, 'STM32CubeMX.ProjectFile', fullfile(root, 'CubeMX', [m '.ioc']));
try, codertarget.data.setParameterValue(cs, 'Connection.SerialModule', 'LPUART1'); catch, end
set_param(m, 'SolverType', 'Fixed-step', 'Solver', 'FixedStepDiscrete', 'FixedStep', '1e-3', ...
    'EnableMultiTasking', 'on', 'StopTime', 'inf');
% ---- watchdog: resets the MCU (driver asleep) if the 1 ms step ever hangs
wd = codeText(m, 'Watchdog', [340 590 480 625], strjoin({ ...
    'function Watchdog(kick)'
    '% The MCU resets, and the driver sleeps, if this stops running for 250 ms.'
    'if coder.target(''Rtw'')'
    '    coder.cinclude(''stm32g4xx_ll_iwdg.h'');'
    '    if kick'
    '        coder.ceval(''LL_IWDG_ReloadCounter'', coder.opaque(''IWDG_TypeDef *'', ''IWDG'', ''HeaderFile'', ''stm32g4xx.h''));'
    '    end'
    'end'}, newline));
kc = put(m, 'kick', 'simulink/Sources/Constant', [300 0 325 20], 'Value', 'true', 'SampleTime', '0.001', 'ShowName', 'off');
level(kc, 'Outport', 1, wd, 'Inport', 1);
wire(m, kc, 1, wd, 1);
save_system(m, file);
fprintf('Saved %s\n', file);
end

function h = code(m, name, pos, root)
h = codeText(m, name, pos, fileread(fullfile(root, 'blocks', [name '.m'])));
end
function h = codeText(m, name, pos, txt)
h = add_block('simulink/User-Defined Functions/MATLAB Function', [m '/' name], 'Position', pos);
ch = sfroot().find('-isa', 'Stateflow.EMChart', 'Path', [m '/' name]);
ch.Script = strrep(txt, sprintf('\r\n'), newline);
end
function h = put(m, name, src, pos, varargin)
h = add_block(src, [m '/' name], 'Position', pos, varargin{:});
end
function wire(m, a, i, b, j)
pa = get_param(a, 'PortHandles');  pb = get_param(b, 'PortHandles');
add_line(m, pa.Outport(i), pb.Inport(j), 'autorouting', 'smart');
end
function bend(m, a, i, b, j, x)                % wire with its vertical part at x
pa = get_param(a, 'PortHandles');  p = get_param(pa.Outport(i), 'Position');
pb = get_param(b, 'PortHandles');  q = get_param(pb.Inport(j), 'Position');
add_line(m, [p; x p(2); x q(2); q]);
end
function y = portY(h, kind, k)
p = get_param(h, 'PortHandles');  p = get_param(p.(kind)(k), 'Position');  y = p(2);
end
function shift(h, dy)
set_param(h, 'Position', get_param(h, 'Position') + [0 dy 0 dy]);
end
function level(h, kh, i, ref, kr, j)            % move h so that the two ports are level
shift(h, portY(ref, kr, j) - portY(h, kh, i));
end
function tag(m, kind, name, blk, k, x, d)
if strcmp(kind, 'Goto'), pk = 'Outport'; else, pk = 'Inport'; end
y = portY(blk, pk, k) + d(2);
h = add_block(['built-in/' kind], sprintf('%s/%s_%s', m, kind, name), 'GotoTag', name, ...
    'Position', [x y - 9 x + 50 y + 9], 'ShowName', 'off');
if strcmp(kind, 'Goto'), wire(m, blk, k, h, 1); else, wire(m, h, 1, blk, k); end
end
function area(m, txt, pos)
persistent n
if isempty(n), n = 0; end
n = n + 1;
h = add_block('built-in/Area', sprintf('%s/area%d', m, n), 'Position', pos);
set_param(h, 'Text', txt);
end
function note(m, txt, pos, fs)
a = Simulink.Annotation([m '/note']);
a.Text = txt;  a.Position = pos;  a.HorizontalAlignment = 'left';  a.FontSize = fs;
end
