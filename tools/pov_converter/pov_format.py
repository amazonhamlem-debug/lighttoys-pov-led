#!/usr/bin/env python3
"""
POV Format Handler
Manages .POV file format creation and parsing
"""

import struct
import zlib

class POVFormat:
    SIGNATURE = b'POV'
    VERSION = 1
    HEADER_SIZE = 16
    
    def __init__(self):
        pass
    
    def create_pov_data(self, frame_data, num_leds, num_frames, speed=100, compression=True):
        """
        Create POV binary data from frame array
        
        Args:
            frame_data: numpy array of shape (num_frames, num_leds, 3)
            num_leds: Number of LEDs
            num_frames: Number of frames
            speed: Animation speed (0-255)
            compression: Enable RLE compression
        
        Returns:
            bytes object containing complete POV file
        """
        # Create header
        header = self._create_header(num_leds, num_frames, speed)
        
        # Flatten frame data to binary
        frame_bytes = self._flatten_frames(frame_data)
        
        # Apply compression if enabled
        if compression:
            frame_bytes = zlib.compress(frame_bytes, level=6)
        
        # Combine header and data
        pov_data = header + frame_bytes
        
        return pov_data
    
    def _create_header(self, num_leds, num_frames, speed):
        """
        Create 16-byte POV header
        
        Structure:
        - 3 bytes: Signature ("POV")
        - 1 byte: Version
        - 2 bytes: Number of LEDs
        - 2 bytes: Number of frames
        - 1 byte: Speed
        - 7 bytes: Reserved
        """
        header = struct.pack(
            '<3sBHHB7s',
            self.SIGNATURE,
            self.VERSION,
            num_leds,
            num_frames,
            speed,
            b'\x00' * 7
        )
        return header
    
    def _flatten_frames(self, frame_data):
        """
        Convert frame array to binary format
        Frame order: RGB bytes sequentially
        """
        flat = frame_data.flatten('C')  # Row-major order
        return flat.astype('uint8').tobytes()
    
    def parse_pov_file(self, pov_data):
        """
        Parse POV binary file
        
        Returns:
            (header_dict, frame_data)
        """
        if len(pov_data) < self.HEADER_SIZE:
            raise ValueError("Invalid POV file: too small")
        
        header_bytes = pov_data[:self.HEADER_SIZE]
        signature, version, num_leds, num_frames, speed, reserved = struct.unpack(
            '<3sBHHB7s',
            header_bytes
        )
        
        if signature != self.SIGNATURE:
            raise ValueError("Invalid POV signature")
        
        if version != self.VERSION:
            raise ValueError(f"Unsupported POV version: {version}")
        
        # Extract frame data
        frame_bytes = pov_data[self.HEADER_SIZE:]
        
        # Try to decompress
        try:
            frame_bytes = zlib.decompress(frame_bytes)
        except:
            pass  # Not compressed
        
        # Parse frames
        bytes_per_frame = num_leds * 3
        if len(frame_bytes) < bytes_per_frame * num_frames:
            raise ValueError("Invalid POV file: insufficient data")
        
        header_dict = {
            'signature': signature,
            'version': version,
            'num_leds': num_leds,
            'num_frames': num_frames,
            'speed': speed
        }
        
        return header_dict, frame_bytes
    
    def get_file_size_estimate(self, num_leds, num_frames, compressed=True):
        """
        Estimate the file size in bytes
        """
        uncompressed = self.HEADER_SIZE + (num_leds * num_frames * 3)
        
        if compressed:
            # Rough estimate: typical compression ratio ~50%
            return int(uncompressed * 0.5)
        else:
            return uncompressed
