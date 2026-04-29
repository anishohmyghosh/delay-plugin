# Long Delay Plugin

> A circular buffer-based long delay effect implemented in **MATLAB** and **JUCE** — featuring a real-time VST3 plugin with an interactive visual display.

**Anish Ghosh** · Audio Software Development Final Project

---

## Overview

This project implements a **long delay audio effect** from scratch in two environments:

1. **MATLAB** — offline processing via a custom `LongDelay` Audio Plugin class
2. **JUCE** — real-time VST3 plugin with a live GUI and animated visualization

The core mechanism is a **circular buffer**: a fixed block of memory that continuously overwrites old samples as new ones come in. A read pointer pulls audio from an earlier point in the buffer and mixes it back into the live signal — creating the delay effect.

---

## Signal Flow

![Delay Signal Flow](Figures/delayflow.png)

| Stage | Description |
|---|---|
| **Input Signal** | Raw audio enters the processor |
| **Set Buffer Size** | Buffer allocated based on delay time × sample rate |
| **Set Read & Write Pointers** | Write at current position, read at `write - bufferSize` |
| **Compute Output** | `output = input + delayed_sample × gain` |
| **Update Pointers** | Advance both pointers, wrap around at buffer end |

---

## Parameters

| Parameter | Range | Description |
|---|---|---|
| **Gain** | `0.0 – 1.0` | Amplitude of the delayed signal relative to dry signal |
| **Time** | `0.1s – 5.0s` | How far back in time the delay is pulled from |

> **Note:** The time minimum is `0.1s` rather than `0` — a buffer size of zero causes a crash since all DSP processing occurs inside the buffer.

---

## MATLAB Implementation

The `LongDelay` class is built as an **Audio Plugin** in MATLAB, taking `delay` and `gain` as constructor parameters.

```matlab
classdef LongDelay < audioPlugin
    properties
        delay   % delay time in seconds
        gain    % amplitude of delayed signal (0–1)
    end
```

**How it works:**
1. Buffer size is computed as `round(delay × fs)` samples
2. A write pointer starts at position `1` and a read pointer is placed `bufferSize` samples behind it
3. For each sample: read the delayed value, mix it with the input (`input + delayed × gain`), write back to buffer, advance both pointers with modular wrap-around

### MATLAB Output

Running `TestScript.m` with a 0.5s delay on a flute recording produces:

![MATLAB Waveform](Figures/MATLAB%20graph.jpg)

The top plot shows the dry input signal. The bottom shows the processed output — note the delayed repetition trailing the original transients.

---

## JUCE Plugin

The MATLAB class was ported to a **real-time VST3 plugin** using the JUCE framework in C++.

### Plugin GUI

![Delay Plugin Screenshot](Figures/delaypluginss.png)

The plugin window (500×300px) features:
- **Gain slider** — horizontal, range `0.0–1.0`
- **Time slider** — horizontal, range `0.1s–5.0s`
- **Live visualization** — two circles that respond to parameter changes in real time (30 Hz refresh)

### Visualization

The visual display abstracts the delay relationship between the dry and wet signals:

- **White circle** (left, fixed) → represents the original signal
- **Cyan circle** (right, dynamic) → represents the delayed signal
  - Moves **right** as delay time increases
  - Grows **larger** as gain increases

### Real-Time Processing

The `processBlock` function implements the same circular buffer logic as MATLAB, adapted for sample-accurate real-time audio:

```cpp
// Read from delay buffer
int readPtr = delayWritePosition[channel] - delayBufferSamples;
if (readPtr < 0) readPtr += delayBufferSamples;

float delayedSample = delayBuffer.getSample(channel, readPtr);

// Mix dry + wet
channelData[n] = inputSample + delayedSample * currGain;

// Write input to buffer, advance write pointer
delayBuffer.setSample(channel, delayWritePosition[channel], inputSample);
delayWritePosition[channel] = (delayWritePosition[channel] + 1) % delayBufferSamples;
```

The `updateBuffer()` method dynamically resizes the delay buffer whenever the Time parameter is changed in the GUI.

---

## Project Structure

```
DSP2 Final/
├── LongDelay.m                  # MATLAB Audio Plugin class
├── TestScript.m                 # Test script with parameter setup and plotting
├── flute.wav                    # Test audio file
├── Figures/
│   ├── delayflow.png            # Signal flow diagram
│   ├── delaypluginss.png        # Plugin GUI screenshot
│   └── MATLAB graph.jpg         # Waveform comparison plot
└── DelayPlugin/
    └── Source/
        ├── PluginProcessor.h/.cpp   # DSP logic, circular buffer, parameters
        └── PluginEditor.h/.cpp      # GUI sliders, visualization, timer
```

---

## Future Work

- **Feedback parameter** — controls how many audible repetitions the delay produces by feeding the output signal back into the buffer (accidentally implemented during development, then factored out for scope)
- **Interactive visualization** — dragging the cyan circle left/right would change delay time; dragging up/down would change gain — similar to how EQ plugins let users interact with the curve directly on the display

---

## Built With

- [MATLAB](https://www.mathworks.com/products/matlab.html) — offline prototyping and waveform visualization
- [JUCE](https://juce.com/) — cross-platform audio plugin framework (VST3)
- C++ — real-time plugin processor and editor
