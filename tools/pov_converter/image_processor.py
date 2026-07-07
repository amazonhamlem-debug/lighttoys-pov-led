#!/usr/bin/env python3
"""
Image Processing Module
Handles image loading and frame generation
"""

from PIL import Image
import numpy as np

class ImageProcessor:
    def __init__(self):
        self.frame_data = None
    
    def process_to_frames(self, image, num_leds, num_frames):
        """
        Convert an image to POV frames
        
        Args:
            image: PIL Image object
            num_leds: Number of LEDs in the strip
            num_frames: Number of frames to generate
        
        Returns:
            numpy array of shape (num_frames, num_leds, 3) with RGB values
        """
        # Convert to RGB if necessary
        if image.mode != 'RGB':
            image = image.convert('RGB')
        
        # Resize image to match LED count and number of frames
        image_resized = image.resize((num_frames, num_leds), Image.Resampling.LANCZOS)
        
        # Convert to numpy array
        img_array = np.array(image_resized, dtype=np.uint8)
        
        # Transpose to get (frames, leds, channels)
        frame_data = np.transpose(img_array, (1, 0, 2))  # (height, width, channels) -> (frames, leds, channels)
        
        self.frame_data = frame_data
        return frame_data
    
    def apply_gamma_correction(self, data, gamma=2.2):
        """
        Apply gamma correction to frame data
        """
        inv_gamma = 1.0 / gamma
        return np.power(data / 255.0, inv_gamma) * 255
    
    def apply_brightness_adjustment(self, data, brightness):
        """
        Adjust brightness of frame data
        
        Args:
            data: numpy array of RGB values
            brightness: 0-255, where 128 is normal
        """
        factor = brightness / 128.0
        adjusted = data * factor
        return np.clip(adjusted, 0, 255).astype(np.uint8)
    
    def apply_color_correction(self, data, correction):
        """
        Apply color correction matrix
        """
        # Simple white balance correction
        r_factor, g_factor, b_factor = correction
        corrected = data.copy().astype(float)
        corrected[:, :, 0] *= r_factor
        corrected[:, :, 1] *= g_factor
        corrected[:, :, 2] *= b_factor
        return np.clip(corrected, 0, 255).astype(np.uint8)
    
    def get_frame(self, frame_index):
        """
        Get a specific frame
        """
        if self.frame_data is None:
            return None
        return self.frame_data[frame_index % len(self.frame_data)]
