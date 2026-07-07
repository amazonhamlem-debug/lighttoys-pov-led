#!/usr/bin/env python3
"""
POV Image Converter - Main GUI Application
Converts standard images (JPG, PNG, GIF) to optimized .POV format
"""

import tkinter as tk
from tkinter import filedialog, messagebox, ttk
from PIL import Image
import os
from image_processor import ImageProcessor
from pov_format import POVFormat

class POVConverterGUI:
    def __init__(self, root):
        self.root = root
        self.root.title("Lighttoys POV Converter")
        self.root.geometry("600x700")
        self.root.resizable(False, False)
        
        self.processor = ImageProcessor()
        self.pov_format = POVFormat()
        self.loaded_image = None
        self.image_path = None
        
        self.create_widgets()
    
    def create_widgets(self):
        # Title
        title = tk.Label(self.root, text="🎆 Lighttoys POV Converter", 
                        font=("Arial", 16, "bold"))
        title.pack(pady=10)
        
        # File selection
        file_frame = ttk.LabelFrame(self.root, text="Image Selection", padding=10)
        file_frame.pack(fill="x", padx=10, pady=5)
        
        self.file_label = tk.Label(file_frame, text="No image loaded", fg="gray")
        self.file_label.pack(side="left", fill="x", expand=True)
        
        tk.Button(file_frame, text="Browse", command=self.load_image).pack(side="right")
        
        # Image parameters
        params_frame = ttk.LabelFrame(self.root, text="Parameters", padding=10)
        params_frame.pack(fill="x", padx=10, pady=5)
        
        # LED count
        tk.Label(params_frame, text="LED Count:").grid(row=0, column=0, sticky="w")
        self.led_count = tk.Spinbox(params_frame, from_=1, to=512, width=10, value=144)
        self.led_count.grid(row=0, column=1, sticky="w")
        
        # Frames per revolution
        tk.Label(params_frame, text="Frames/Revolution:").grid(row=1, column=0, sticky="w")
        self.frames_per_rev = tk.Spinbox(params_frame, from_=60, to=1000, width=10, value=240)
        self.frames_per_rev.grid(row=1, column=1, sticky="w")
        
        # Speed
        tk.Label(params_frame, text="Animation Speed:").grid(row=2, column=0, sticky="w")
        self.speed = tk.Spinbox(params_frame, from_=0, to=255, width=10, value=100)
        self.speed.grid(row=2, column=1, sticky="w")
        
        # Compression
        tk.Label(params_frame, text="Compression:").grid(row=3, column=0, sticky="w")
        self.compression = tk.BooleanVar(value=True)
        tk.Checkbutton(params_frame, text="Enable RLE Compression", variable=self.compression).grid(row=3, column=1, sticky="w")
        
        # Preview
        preview_frame = ttk.LabelFrame(self.root, text="Preview", padding=10)
        preview_frame.pack(fill="both", expand=True, padx=10, pady=5)
        
        self.preview_canvas = tk.Canvas(preview_frame, bg="black", width=580, height=200)
        self.preview_canvas.pack()
        
        # Output info
        info_frame = ttk.LabelFrame(self.root, text="Output Information", padding=10)
        info_frame.pack(fill="x", padx=10, pady=5)
        
        self.info_text = tk.Text(info_frame, height=4, width=70, state="disabled")
        self.info_text.pack()
        
        # Buttons
        button_frame = tk.Frame(self.root)
        button_frame.pack(fill="x", padx=10, pady=10)
        
        tk.Button(button_frame, text="Convert", command=self.convert_image, 
                 bg="green", fg="white", width=15).pack(side="left", padx=5)
        tk.Button(button_frame, text="Save As", command=self.save_image, 
                 bg="blue", fg="white", width=15).pack(side="left", padx=5)
        tk.Button(button_frame, text="Exit", command=self.root.quit, 
                 bg="red", fg="white", width=15).pack(side="right", padx=5)
    
    def load_image(self):
        file_path = filedialog.askopenfilename(
            filetypes=[("Images", "*.jpg *.jpeg *.png *.gif"), ("All Files", "*.*")]
        )
        
        if file_path:
            try:
                self.loaded_image = Image.open(file_path)
                self.image_path = file_path
                filename = os.path.basename(file_path)
                self.file_label.config(text=filename, fg="black")
                self.update_preview()
                self.update_info()
            except Exception as e:
                messagebox.showerror("Error", f"Failed to load image: {str(e)}")
    
    def update_preview(self):
        if not self.loaded_image:
            return
        
        # Resize for preview
        preview_img = self.loaded_image.copy()
        preview_img.thumbnail((580, 200), Image.Resampling.LANCZOS)
        
        # Convert to PhotoImage and display
        from PIL import ImageTk
        photo = ImageTk.PhotoImage(preview_img)
        self.preview_canvas.create_image(290, 100, image=photo)
        self.preview_canvas.image = photo
    
    def update_info(self):
        if not self.loaded_image:
            return
        
        width, height = self.loaded_image.size
        num_frames = int(self.frames_per_rev.get())
        num_leds = int(self.led_count.get())
        
        # Estimate file size
        bytes_per_frame = num_leds * 3  # RGB
        uncompressed_size = bytes_per_frame * num_frames
        estimated_size = uncompressed_size // 2 if self.compression.get() else uncompressed_size
        
        info = f"Image Size: {width}x{height}px\n"
        info += f"Uncompressed: {uncompressed_size:,} bytes\n"
        info += f"Estimated (compressed): {estimated_size:,} bytes\n"
        info += f"LED Count: {num_leds} | Frames: {num_frames}"
        
        self.info_text.config(state="normal")
        self.info_text.delete("1.0", tk.END)
        self.info_text.insert("1.0", info)
        self.info_text.config(state="disabled")
    
    def convert_image(self):
        if not self.loaded_image:
            messagebox.showwarning("Warning", "Please load an image first")
            return
        
        try:
            num_leds = int(self.led_count.get())
            num_frames = int(self.frames_per_rev.get())
            speed = int(self.speed.get())
            compression = self.compression.get()
            
            # Process image
            frame_data = self.processor.process_to_frames(
                self.loaded_image,
                num_leds,
                num_frames
            )
            
            # Create POV data
            self.pov_data = self.pov_format.create_pov_data(
                frame_data,
                num_leds,
                num_frames,
                speed,
                compression
            )
            
            messagebox.showinfo("Success", f"Conversion complete!\nOutput size: {len(self.pov_data)} bytes")
            self.update_info()
        except Exception as e:
            messagebox.showerror("Error", f"Conversion failed: {str(e)}")
    
    def save_image(self):
        if not hasattr(self, 'pov_data') or not self.pov_data:
            messagebox.showwarning("Warning", "Please convert an image first")
            return
        
        file_path = filedialog.asksaveasfilename(
            defaultextension=".pov",
            filetypes=[("POV Files", "*.pov"), ("All Files", "*.*")]
        )
        
        if file_path:
            try:
                with open(file_path, 'wb') as f:
                    f.write(self.pov_data)
                messagebox.showinfo("Success", f"File saved to:\n{file_path}")
            except Exception as e:
                messagebox.showerror("Error", f"Failed to save file: {str(e)}")

if __name__ == "__main__":
    root = tk.Tk()
    app = POVConverterGUI(root)
    root.mainloop()
