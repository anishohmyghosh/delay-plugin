classdef LongDelay < audioPlugin
    properties
        delay
        gain
    end
    
    methods
        function obj = LongDelay(delay, gain)
            % Construct an instance of this class
            obj.delay = delay;
            obj.gain = gain;
        end

        
        function [y, obj] = process(obj, x, fs)
            % Load audio file
            audio = x;

            bufferSize = round(obj.delay * fs); % Determine buffer size

            numSamples = length(audio);
            y = zeros(size(audio));
            buffer = zeros(bufferSize, 1); % Initialize buffer

            % Initialize pointers
            writePtr = 1;
            readPtr = 1;
            for channel = 1:size(x,2)
                for n = 1:numSamples

                    readPtr = readPtr - bufferSize;

                    if readPtr < 1
                        readPtr = readPtr + bufferSize;
                    end

                    inputSample = audio(n, channel);

                    delayedSample = buffer(readPtr);

                    % Compute output sample
                    y(n, channel) = inputSample + delayedSample *obj.gain;

                    % Store new sample in buffer with feedback
                    buffer(writePtr) = y(n);

                    % Update write pointer
                    writePtr = mod(writePtr, bufferSize) + 1;
                    readPtr = mod(writePtr - bufferSize - 1, bufferSize) + 1;

                end
            end
        end
    end
end
