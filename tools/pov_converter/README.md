# POV Converter Documentation

## Overview
The POV Converter tool transforms standard images (JPG, PNG, GIF) into the optimized `.POV` binary format used by Lighttoys LED devices.

## Installation

```bash
cd tools/pov_converter
pip install -r requirements.txt
```

## Usage

### GUI Mode
```bash
python gui.py
```

### Command Line Mode
```bash
python converter.py input.jpg -o output.pov --leds 144 --frames 240
```

### Options
- `--leds` - Number of LEDs in strip (default: 144)
- `--frames` - Frames per revolution (default: 240)
- `--speed` - Animation speed 0-255 (default: 100)
- `--compression` - Enable RLE compression
- `--gamma` - Gamma correction factor (default: 2.2)
- `-v` - Verbose output

## POV File Format

### Header (16 bytes)
```
Offset  Size  Field
0       3     Signature ("POV")
3       1     Version (1)
4       2     Number of LEDs
6       2     Number of frames
8       1     Speed (0-255)
9       7     Reserved
```

### Data Section
- Raw RGB frame data (3 bytes per LED)
- Optional zlib compression
- Format: RGB bytes in sequential order

## Image Processing

Images are automatically:
1. Converted to RGB color space
2. Resized to match LED count × Frame count
3. Converted to binary RGB format
4. Optionally compressed with zlib

## Examples

### Convert a single image
```bash
python converter.py photo.jpg -o photo.pov
```

### High-resolution animation
```bash
python converter.py animation.gif -o anim.pov --leds 288 --frames 360 --compression
```

### With gamma correction
```bash
python converter.py image.png -o output.pov --gamma 2.0
```
