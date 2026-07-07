#!/usr/bin/env python3
"""
Main Converter Script
Command-line interface for POV conversion
"""

import argparse
import sys
from pathlib import Path
from PIL import Image
from image_processor import ImageProcessor
from pov_format import POVFormat

def main():
    parser = argparse.ArgumentParser(
        description='Lighttoys POV Image Converter',
        formatter_class=argparse.RawDescriptionHelpFormatter,
        epilog="""
Examples:
  python converter.py input.jpg -o output.pov --leds 144 --frames 240
  python converter.py animation.gif -o anim.pov --compression
        """
    )
    
    parser.add_argument('input', help='Input image file (JPG, PNG, GIF)')
    parser.add_argument('-o', '--output', help='Output .POV file path')
    parser.add_argument('--leds', type=int, default=144, help='Number of LEDs (default: 144)')
    parser.add_argument('--frames', type=int, default=240, help='Frames per revolution (default: 240)')
    parser.add_argument('--speed', type=int, default=100, help='Animation speed 0-255 (default: 100)')
    parser.add_argument('--compression', action='store_true', help='Enable compression')
    parser.add_argument('--gamma', type=float, default=2.2, help='Gamma correction (default: 2.2)')
    parser.add_argument('-v', '--verbose', action='store_true', help='Verbose output')
    
    args = parser.parse_args()
    
    # Validate input
    input_path = Path(args.input)
    if not input_path.exists():
        print(f"Error: Input file not found: {args.input}", file=sys.stderr)
        return 1
    
    # Determine output path
    if args.output:
        output_path = Path(args.output)
    else:
        output_path = input_path.with_suffix('.pov')
    
    try:
        if args.verbose:
            print(f"Loading image: {input_path}")
        
        # Load image
        image = Image.open(input_path)
        
        if args.verbose:
            print(f"Image size: {image.size}")
            print(f"Image mode: {image.mode}")
            print(f"Processing to {args.leds} LEDs x {args.frames} frames")
        
        # Process image
        processor = ImageProcessor()
        frame_data = processor.process_to_frames(image, args.leds, args.frames)
        
        if args.verbose:
            print(f"Frame data shape: {frame_data.shape}")
        
        # Create POV file
        pov_format = POVFormat()
        pov_data = pov_format.create_pov_data(
            frame_data,
            args.leds,
            args.frames,
            args.speed,
            args.compression
        )
        
        # Save file
        output_path.write_bytes(pov_data)
        
        if args.verbose:
            uncompressed_size = args.leds * args.frames * 3 + 16
            compression_ratio = (1 - len(pov_data) / uncompressed_size) * 100
            print(f"File saved: {output_path}")
            print(f"Output size: {len(pov_data):,} bytes")
            print(f"Uncompressed: {uncompressed_size:,} bytes")
            if args.compression:
                print(f"Compression ratio: {compression_ratio:.1f}%")
        else:
            print(f"✓ Converted: {args.input} → {output_path}")
        
        return 0
    
    except Exception as e:
        print(f"Error: {str(e)}", file=sys.stderr)
        if args.verbose:
            import traceback
            traceback.print_exc()
        return 1

if __name__ == '__main__':
    sys.exit(main())
