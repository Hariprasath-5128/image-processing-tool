import subprocess
import tkinter as tk
from tkinter import filedialog, messagebox, ttk
from tkinterdnd2 import TkinterDnD, DND_FILES
from PIL import Image, ImageTk
import os
import sys


# ===== PROJECT CONFIGURATION =====
PROJECT_ROOT = os.path.abspath(os.path.join(os.path.dirname(__file__), "..", ".."))
FILTERS_DIR = os.path.join(PROJECT_ROOT, "src", "filters")
EXE_EXT = ".exe" if sys.platform == "win32" else ""


# ===== COLOR SCHEME =====
class Colors:
    """Modern dark theme color palette"""
    BG_DARK = "#1a1a1a"
    BG_MEDIUM = "#2d2d2d"
    BG_LIGHT = "#3d3d3d"
    ACCENT_PRIMARY = "#4CAF50"
    ACCENT_HOVER = "#45a049"
    ACCENT_SECONDARY = "#2196F3"
    TEXT_PRIMARY = "#ffffff"
    TEXT_SECONDARY = "#b0b0b0"
    BORDER = "#444444"
    ERROR = "#f44336"
    SUCCESS = "#4CAF50"


# ===== MAIN APPLICATION CLASS =====
class ImageProcessingApp:
    def __init__(self, root):
        self.root = root
        self.setup_window()
        self.create_variables()
        self.create_ui()
        
    def setup_window(self):
        """Configure main window properties"""
        self.root.title("Image Processing Tool")
        self.root.state('zoomed')  # For Windows
        ###  self.root.attributes('-zoomed', True)  # For Linux
        self.root.minsize(800, 600)
        self.root.config(bg=Colors.BG_DARK)
        
        # Center window on screen
        self.center_window()
        
        # Make window responsive
        self.root.grid_rowconfigure(0, weight=1)
        self.root.grid_columnconfigure(0, weight=1)
        
    def center_window(self):
        """Center the window on screen"""
        self.root.update_idletasks()
        width = self.root.winfo_width()
        height = self.root.winfo_height()
        x = (self.root.winfo_screenwidth() // 2) - (width // 2)
        y = (self.root.winfo_screenheight() // 2) - (height // 2)
        self.root.geometry(f'{width}x{height}+{x}+{y}')
        
    def create_variables(self):
        """Initialize application variables"""
        self.input_image_var = tk.StringVar()
        self.output_image_var = tk.StringVar()
        self.processing_type_var = tk.StringVar(value="Edge Detection")
        
        # Filter parameters
        self.rgb_values = {"red": 1.0, "green": 1.0, "blue": 1.0}
        self.brightness_value = {"brightness": 0}
        self.posterization_values = {"levels": 8}
        self.solarization_values = {"threshold": 128}
        
        # Trace changes to processing type
        self.processing_type_var.trace_add("write", self.on_processing_type_change)
        
    def create_ui(self):
        """Create the main user interface"""
        # Main container with padding
        main_container = tk.Frame(self.root, bg=Colors.BG_DARK)
        main_container.grid(row=0, column=0, sticky="nsew", padx=20, pady=20)
        main_container.grid_rowconfigure(1, weight=1)
        main_container.grid_columnconfigure(0, weight=1)
        
        # Header
        self.create_header(main_container)
        
        # Content area
        content_frame = tk.Frame(main_container, bg=Colors.BG_DARK)
        content_frame.grid(row=1, column=0, sticky="nsew", pady=20)
        content_frame.grid_columnconfigure(0, weight=1)
        content_frame.grid_columnconfigure(1, weight=1)
        content_frame.grid_rowconfigure(0, weight=1)
        
        # Left panel (Input/Output)
        self.create_io_panel(content_frame)
        
        # Right panel (Preview and Controls)
        self.create_control_panel(content_frame)
        
        # Footer with action buttons
        self.create_footer(main_container)
        
    def create_header(self, parent):
        """Create application header with title and icon"""
        header_frame = tk.Frame(parent, bg=Colors.BG_MEDIUM, height=80)
        header_frame.grid(row=0, column=0, sticky="ew")
        header_frame.grid_propagate(False)
        
        # Title
        title = tk.Label(
            header_frame,
            text="🖼️ Image Processing Tool",
            font=("Segoe UI", 28, "bold"),
            bg=Colors.BG_MEDIUM,
            fg=Colors.TEXT_PRIMARY
        )
        title.pack(pady=15)
        
        # Subtitle
        subtitle = tk.Label(
            header_frame,
            text="Professional Image Filters & Effects",
            font=("Segoe UI", 12),
            bg=Colors.BG_MEDIUM,
            fg=Colors.TEXT_SECONDARY
        )
        subtitle.pack()
        
    def create_io_panel(self, parent):
        """Create input/output file selection panel"""
        io_frame = tk.Frame(parent, bg=Colors.BG_MEDIUM, relief="flat", bd=2)
        io_frame.grid(row=0, column=0, sticky="nsew", padx=(0, 10))
        io_frame.grid_columnconfigure(0, weight=1)
        
        # Input section
        input_label = tk.Label(
            io_frame,
            text="📁 Input Image",
            font=("Segoe UI", 14, "bold"),
            bg=Colors.BG_MEDIUM,
            fg=Colors.TEXT_PRIMARY,
            anchor="w"
        )
        input_label.grid(row=0, column=0, sticky="ew", padx=20, pady=(20, 10))
        
        # Drag and drop area for input
        self.input_drop_frame = tk.Frame(
            io_frame,
            bg=Colors.BG_LIGHT,
            relief="solid",
            bd=2,
            highlightbackground=Colors.BORDER,
            highlightthickness=2
        )
        self.input_drop_frame.grid(row=1, column=0, sticky="ew", padx=20, pady=10)
        
        self.input_drop_frame.drop_target_register(DND_FILES)
        self.input_drop_frame.dnd_bind('<<Drop>>', self.drop_input_image)
        
        drop_label = tk.Label(
            self.input_drop_frame,
            text="🖱️ Drag & Drop Image Here\n\nor click Browse below",
            font=("Segoe UI", 11),
            bg=Colors.BG_LIGHT,
            fg=Colors.TEXT_SECONDARY,
            height=5
        )
        drop_label.pack(expand=True, fill="both", pady=30)
        
        # Input file path display
        self.input_entry = tk.Entry(
            io_frame,
            textvariable=self.input_image_var,
            font=("Segoe UI", 10),
            bg=Colors.BG_LIGHT,
            fg=Colors.TEXT_PRIMARY,
            relief="flat",
            insertbackground=Colors.TEXT_PRIMARY
        )
        self.input_entry.grid(row=2, column=0, sticky="ew", padx=20, pady=5)
        
        # Browse button
        browse_input_btn = self.create_button(
            io_frame,
            "📂 Browse Input File",
            self.select_input_image,
            Colors.ACCENT_SECONDARY
        )
        browse_input_btn.grid(row=3, column=0, sticky="ew", padx=20, pady=10)
        
        # Separator
        separator = tk.Frame(io_frame, bg=Colors.BORDER, height=2)
        separator.grid(row=4, column=0, sticky="ew", padx=20, pady=20)
        
        # Output section
        output_label = tk.Label(
            io_frame,
            text="💾 Output Location",
            font=("Segoe UI", 14, "bold"),
            bg=Colors.BG_MEDIUM,
            fg=Colors.TEXT_PRIMARY,
            anchor="w"
        )
        output_label.grid(row=5, column=0, sticky="ew", padx=20, pady=(10, 10))
        
        # Output file path display
        self.output_entry = tk.Entry(
            io_frame,
            textvariable=self.output_image_var,
            font=("Segoe UI", 10),
            bg=Colors.BG_LIGHT,
            fg=Colors.TEXT_PRIMARY,
            relief="flat",
            insertbackground=Colors.TEXT_PRIMARY
        )
        self.output_entry.grid(row=6, column=0, sticky="ew", padx=20, pady=5)
        
        # Browse output button
        browse_output_btn = self.create_button(
            io_frame,
            "📂 Browse Output Location",
            self.select_output_image,
            Colors.ACCENT_SECONDARY
        )
        browse_output_btn.grid(row=7, column=0, sticky="ew", padx=20, pady=(10, 20))
        
    def create_control_panel(self, parent):
        """Create filter selection and preview panel"""
        control_frame = tk.Frame(parent, bg=Colors.BG_MEDIUM, relief="flat", bd=2)
        control_frame.grid(row=0, column=1, sticky="nsew", padx=(10, 0))
        control_frame.grid_columnconfigure(0, weight=1)
        control_frame.grid_rowconfigure(1, weight=1)
        
        # Filter selection
        filter_label = tk.Label(
            control_frame,
            text="🎨 Select Filter",
            font=("Segoe UI", 14, "bold"),
            bg=Colors.BG_MEDIUM,
            fg=Colors.TEXT_PRIMARY,
            anchor="w"
        )
        filter_label.grid(row=0, column=0, sticky="ew", padx=20, pady=(20, 10))
        
        # Styled dropdown
        style = ttk.Style()
        style.theme_use('clam')
        style.configure(
            'Custom.TMenubutton',
            background=Colors.BG_LIGHT,
            foreground=Colors.TEXT_PRIMARY,
            borderwidth=1,
            relief="flat",
            font=("Segoe UI", 11)
        )
        
        filters = [
            "Edge Detection", "Grayscale", "Solarize", "Sharpness Filter",
            "Sketch", "Sepia Filter", "Posterization", "Negative Image",
            "Kaleidoscope Effect", "RGB Tint", "Emboss", "Vignette",
            "Brightness Adjust"
        ]
        
        # Create custom dropdown frame
        dropdown_frame = tk.Frame(control_frame, bg=Colors.BG_LIGHT, relief="solid", bd=1)
        dropdown_frame.grid(row=1, column=0, sticky="ew", padx=20, pady=10)
        
        self.filter_dropdown = tk.OptionMenu(
            dropdown_frame,
            self.processing_type_var,
            *filters
        )
        self.filter_dropdown.config(
            bg=Colors.BG_LIGHT,
            fg=Colors.TEXT_PRIMARY,
            activebackground=Colors.ACCENT_PRIMARY,
            activeforeground=Colors.TEXT_PRIMARY,
            relief="flat",
            font=("Segoe UI", 11),
            highlightthickness=0,
            bd=0
        )
        self.filter_dropdown["menu"].config(
            bg=Colors.BG_LIGHT,
            fg=Colors.TEXT_PRIMARY,
            activebackground=Colors.ACCENT_PRIMARY,
            activeforeground=Colors.TEXT_PRIMARY,
            font=("Segoe UI", 10)
        )
        self.filter_dropdown.pack(expand=True, fill="both", padx=2, pady=2)
        
        # Info section
        info_frame = tk.Frame(control_frame, bg=Colors.BG_LIGHT, relief="flat")
        info_frame.grid(row=2, column=0, sticky="nsew", padx=20, pady=10)
        info_frame.grid_rowconfigure(0, weight=1)
        
        self.info_text = tk.Text(
            info_frame,
            font=("Segoe UI", 10),
            bg=Colors.BG_LIGHT,
            fg=Colors.TEXT_SECONDARY,
            relief="flat",
            wrap="word",
            height=10,
            state="disabled"
        )
        self.info_text.pack(expand=True, fill="both", padx=15, pady=15)
        
        # Update info text
        self.update_filter_info()
        
    def create_footer(self, parent):
        """Create footer with action buttons"""
        footer_frame = tk.Frame(parent, bg=Colors.BG_DARK)
        footer_frame.grid(row=2, column=0, sticky="ew", pady=(20, 0))
        footer_frame.grid_columnconfigure(0, weight=1)
        footer_frame.grid_columnconfigure(1, weight=1)
        
        # Clear button
        clear_btn = self.create_button(
            footer_frame,
            "🗑️ Clear All",
            self.clear_all,
            Colors.ERROR,
            width=20
        )
        clear_btn.grid(row=0, column=0, padx=(0, 10), sticky="e")
        
        # Process button
        process_btn = self.create_button(
            footer_frame,
            "▶️ Process Image",
            self.run_processing,
            Colors.ACCENT_PRIMARY,
            width=20
        )
        process_btn.grid(row=0, column=1, padx=(10, 0), sticky="w")
        
    def create_button(self, parent, text, command, color, width=None):
        """Create a styled button"""
        btn = tk.Button(
            parent,
            text=text,
            command=command,
            bg=color,
            fg=Colors.TEXT_PRIMARY,
            font=("Segoe UI", 12, "bold"),
            relief="flat",
            bd=0,
            padx=20,
            pady=12,
            cursor="hand2",
            width=width
        )
        
        # Hover effects
        def on_enter(e):
            btn['bg'] = Colors.ACCENT_HOVER if color == Colors.ACCENT_PRIMARY else color
            
        def on_leave(e):
            btn['bg'] = color
            
        btn.bind("<Enter>", on_enter)
        btn.bind("<Leave>", on_leave)
        
        return btn
        
    def update_filter_info(self):
        """Update info text based on selected filter"""
        filter_info = {
            "Edge Detection": "Detects edges using the Sobel operator. Creates a sketch-like outline of objects in the image.",
            "Grayscale": "Converts the image to black and white using standard luminance formula.",
            "Solarize": "Inverts pixels above a threshold value, creating a posterized effect.",
            "Sharpness Filter": "Enhances image details and edges using a 3x3 sharpening kernel.",
            "Sketch": "Creates a pencil sketch effect using edge detection and inversion.",
            "Sepia Filter": "Applies a warm, vintage brown tone to the image.",
            "Posterization": "Reduces the number of colors to create a poster-like effect.",
            "Negative Image": "Inverts all color values to create a photo negative.",
            "Kaleidoscope Effect": "Creates a symmetrical kaleidoscope pattern.",
            "RGB Tint": "Applies custom color tint by adjusting RGB channels individually.",
            "Emboss": "Creates a 3D raised relief effect.",
            "Vignette": "Darkens the corners and edges of the image.",
            "Brightness Adjust": "Adjusts overall image brightness."
        }
        
        selected_filter = self.processing_type_var.get()
        info = filter_info.get(selected_filter, "No information available.")
        
        self.info_text.config(state="normal")
        self.info_text.delete("1.0", "end")
        self.info_text.insert("1.0", f"ℹ️ About {selected_filter}:\n\n{info}")
        self.info_text.config(state="disabled")
        
    def select_input_image(self, event=None):
        """Open file dialog to select input image"""
        input_path = filedialog.askopenfilename(
            title="Select an input image",
            filetypes=[("BMP files", "*.bmp"), ("All files", "*.*")]
        )
        if input_path:
            self.input_image_var.set(input_path)
            
    def drop_input_image(self, event):
        """Handle drag and drop for input image"""
        # Clean the path (remove curly braces if present)
        path = event.data.strip('{}')
        self.input_image_var.set(path)
        
    def select_output_image(self):
        """Open file dialog to select output location"""
        output_path = filedialog.asksaveasfilename(
            title="Save the output image",
            defaultextension=".bmp",
            filetypes=[("BMP files", "*.bmp"), ("All files", "*.*")]
        )
        if output_path:
            self.output_image_var.set(output_path)
            
    def clear_all(self):
        """Clear all inputs"""
        self.input_image_var.set("")
        self.output_image_var.set("")
        
    def on_processing_type_change(self, *args):
        """Handle filter selection changes"""
        filter_type = self.processing_type_var.get()
        
        # Update info panel
        self.update_filter_info()
        
        # Show parameter dialogs for specific filters
        if filter_type == "RGB Tint":
            self.get_rgb_values_from_user()
        elif filter_type == "Brightness Adjust":
            self.get_brightness_value_from_user()
        elif filter_type == "Posterization":
            self.get_posterization_levels()
        elif filter_type == "Solarize":
            self.get_solarization_threshold()
            
    # ===== PARAMETER DIALOGS =====
    def create_parameter_dialog(self, title, fields):
        """Create a modern parameter input dialog"""
        dialog = tk.Toplevel(self.root)
        dialog.title(title)
        dialog.geometry("400x300")
        dialog.config(bg=Colors.BG_MEDIUM)
        dialog.transient(self.root)
        dialog.grab_set()
        
        # Center dialog
        dialog.update_idletasks()
        x = (dialog.winfo_screenwidth() // 2) - (400 // 2)
        y = (dialog.winfo_screenheight() // 2) - (300 // 2)
        dialog.geometry(f"400x300+{x}+{y}")
        
        # Title
        title_label = tk.Label(
            dialog,
            text=title,
            font=("Segoe UI", 16, "bold"),
            bg=Colors.BG_MEDIUM,
            fg=Colors.TEXT_PRIMARY
        )
        title_label.pack(pady=20)
        
        # Fields frame
        fields_frame = tk.Frame(dialog, bg=Colors.BG_MEDIUM)
        fields_frame.pack(pady=10, padx=30, fill="both", expand=True)
        
        entries = {}
        for i, (label, default) in enumerate(fields.items()):
            tk.Label(
                fields_frame,
                text=label,
                font=("Segoe UI", 11),
                bg=Colors.BG_MEDIUM,
                fg=Colors.TEXT_PRIMARY,
                anchor="w"
            ).grid(row=i*2, column=0, sticky="w", pady=(10, 5))
            
            var = tk.StringVar(value=str(default))
            entry = tk.Entry(
                fields_frame,
                textvariable=var,
                font=("Segoe UI", 11),
                bg=Colors.BG_LIGHT,
                fg=Colors.TEXT_PRIMARY,
                relief="flat",
                insertbackground=Colors.TEXT_PRIMARY
            )
            entry.grid(row=i*2+1, column=0, sticky="ew", pady=(0, 10))
            entries[label] = var
            
        fields_frame.grid_columnconfigure(0, weight=1)
        
        return dialog, entries
        
    def get_rgb_values_from_user(self):
        """Get RGB multiplier values from user"""
        def save_values():
            try:
                red = float(entries["Red Multiplier"].get())
                green = float(entries["Green Multiplier"].get())
                blue = float(entries["Blue Multiplier"].get())
                
                if red <= 0 or green <= 0 or blue <= 0:
                    messagebox.showerror("Error", "Values must be positive numbers.")
                    return
                    
                self.rgb_values["red"] = red
                self.rgb_values["green"] = green
                self.rgb_values["blue"] = blue
                dialog.destroy()
            except ValueError:
                messagebox.showerror("Error", "Please enter valid numbers.")
                
        dialog, entries = self.create_parameter_dialog(
            "RGB Tint Settings",
            {
                "Red Multiplier": 1.1,
                "Green Multiplier": 1.05,
                "Blue Multiplier": 1.0
            }
        )
        
        apply_btn = self.create_button(dialog, "✓ Apply", save_values, Colors.ACCENT_PRIMARY)
        apply_btn.pack(pady=20)
        
    def get_brightness_value_from_user(self):
        """Get brightness adjustment value from user"""
        def save_value():
            try:
                brightness = int(entries["Brightness (-255 to 255)"].get())
                if brightness < -255 or brightness > 255:
                    messagebox.showerror("Error", "Value must be between -255 and 255.")
                    return
                self.brightness_value["brightness"] = brightness
                dialog.destroy()
            except ValueError:
                messagebox.showerror("Error", "Please enter a valid integer.")
                
        dialog, entries = self.create_parameter_dialog(
            "Brightness Adjustment",
            {"Brightness (-255 to 255)": 50}
        )
        
        apply_btn = self.create_button(dialog, "✓ Apply", save_value, Colors.ACCENT_PRIMARY)
        apply_btn.pack(pady=20)
        
    def get_posterization_levels(self):
        """Get posterization levels from user"""
        def save_value():
            try:
                levels = int(entries["Levels (2-256)"].get())
                if levels < 2 or levels > 256:
                    messagebox.showerror("Error", "Levels must be between 2 and 256.")
                    return
                self.posterization_values["levels"] = levels
                dialog.destroy()
            except ValueError:
                messagebox.showerror("Error", "Please enter a valid integer.")
                
        dialog, entries = self.create_parameter_dialog(
            "Posterization Levels",
            {"Levels (2-256)": 8}
        )
        
        apply_btn = self.create_button(dialog, "✓ Apply", save_value, Colors.ACCENT_PRIMARY)
        apply_btn.pack(pady=20)
        
    def get_solarization_threshold(self):
        """Get solarization threshold from user"""
        def save_value():
            try:
                threshold = int(entries["Threshold (0-255)"].get())
                if threshold < 0 or threshold > 255:
                    messagebox.showerror("Error", "Threshold must be between 0 and 255.")
                    return
                self.solarization_values["threshold"] = threshold
                dialog.destroy()
            except ValueError:
                messagebox.showerror("Error", "Please enter a valid integer.")
                
        dialog, entries = self.create_parameter_dialog(
            "Solarization Threshold",
            {"Threshold (0-255)": 128}
        )
        
        apply_btn = self.create_button(dialog, "✓ Apply", save_value, Colors.ACCENT_PRIMARY)
        apply_btn.pack(pady=20)
        
    def show_output_image(self):
        """Display input and output images side by side"""
        input_path = self.input_image_var.get()
        output_path = self.output_image_var.get()
        
        if not os.path.exists(output_path):
            messagebox.showerror("Error", "Output image not found!")
            return
            
        if not os.path.exists(input_path):
            messagebox.showerror("Error", "Input image not found!")
            return
            
        # Create popup window
        popup = tk.Toplevel(self.root)
        popup.title("Processing Result")
        popup.geometry("800x500")
        popup.config(bg=Colors.BG_DARK)
        popup.transient(self.root)
        
        # Title
        title = tk.Label(
            popup,
            text="Before & After Comparison",
            font=("Segoe UI", 18, "bold"),
            bg=Colors.BG_DARK,
            fg=Colors.TEXT_PRIMARY
        )
        title.pack(pady=20)
        
        # Image container
        img_frame = tk.Frame(popup, bg=Colors.BG_DARK)
        img_frame.pack(expand=True, fill="both", padx=20, pady=10)
        img_frame.grid_columnconfigure(0, weight=1)
        img_frame.grid_columnconfigure(1, weight=1)
        
        # Load and display images
        try:
            # Input image
            input_img = Image.open(input_path)
            input_img.thumbnail((350, 350))
            input_photo = ImageTk.PhotoImage(input_img)
            
            input_container = tk.Frame(img_frame, bg=Colors.BG_MEDIUM, relief="solid", bd=2)
            input_container.grid(row=0, column=0, padx=10, pady=10, sticky="nsew")
            
            tk.Label(
                input_container,
                text="Original",
                font=("Segoe UI", 12, "bold"),
                bg=Colors.BG_MEDIUM,
                fg=Colors.TEXT_PRIMARY
            ).pack(pady=10)
            
            input_label = tk.Label(input_container, image=input_photo, bg=Colors.BG_MEDIUM)
            input_label.image = input_photo
            input_label.pack(padx=10, pady=10)
            
            # Output image
            output_img = Image.open(output_path)
            output_img.thumbnail((350, 350))
            output_photo = ImageTk.PhotoImage(output_img)
            
            output_container = tk.Frame(img_frame, bg=Colors.BG_MEDIUM, relief="solid", bd=2)
            output_container.grid(row=0, column=1, padx=10, pady=10, sticky="nsew")
            
            tk.Label(
                output_container,
                text="Processed",
                font=("Segoe UI", 12, "bold"),
                bg=Colors.BG_MEDIUM,
                fg=Colors.TEXT_PRIMARY
            ).pack(pady=10)
            
            output_label = tk.Label(output_container, image=output_photo, bg=Colors.BG_MEDIUM)
            output_label.image = output_photo
            output_label.pack(padx=10, pady=10)
            
        except Exception as e:
            messagebox.showerror("Error", f"Failed to load images: {e}")
            popup.destroy()
            return
            
        # Close button
        close_btn = self.create_button(popup, "✓ Close", popup.destroy, Colors.ACCENT_PRIMARY)
        close_btn.pack(pady=20)
        
    def run_processing(self):
        """Execute the selected image processing filter"""
        input_image = self.input_image_var.get()
        output_image = self.output_image_var.get()
        processing_type = self.processing_type_var.get()
        
        if not input_image or not output_image:
            messagebox.showerror("Error", "Please select both input and output locations.")
            return
            
        # Filter mapping
        filter_map = {
            "Edge Detection": ("edge_detection", []),
            "Grayscale": ("grey_scale", []),
            "Sketch": ("sketch", []),
            "Negative Image": ("negative", []),
            "Kaleidoscope Effect": ("kaleidoscope_effect", []),
            "Sepia Filter": ("sepia_filter", []),
            "Vignette": ("vignette", []),
            "Emboss": ("emboss", []),
            "Sharpness Filter": ("sharpness_filter", [])
        }
        
        # Filters with parameters
        if processing_type == "Brightness Adjust":
            filter_name = "brightness_adjust"
            extra_args = [str(self.brightness_value["brightness"])]
        elif processing_type == "Posterization":
            filter_name = "posterization"
            extra_args = [str(self.posterization_values["levels"])]
        elif processing_type == "Solarize":
            filter_name = "solarize"
            extra_args = [str(self.solarization_values["threshold"])]
        elif processing_type == "RGB Tint":
            filter_name = "rgb_tint"
            extra_args = [
                str(self.rgb_values["red"]),
                str(self.rgb_values["green"]),
                str(self.rgb_values["blue"])
            ]
        elif processing_type in filter_map:
            filter_name, extra_args = filter_map[processing_type]
        else:
            messagebox.showerror("Error", "Invalid processing type selected.")
            return
            
        # Build command
        executable_path = os.path.join(FILTERS_DIR, filter_name, filter_name + EXE_EXT)
        command = [executable_path, input_image, output_image] + extra_args
        
        try:
            subprocess.run(command, check=True)
            messagebox.showinfo(
                "Success",
                f"✓ {processing_type} applied successfully!\n\nOutput: {output_image}"
            )
            self.show_output_image()
        except FileNotFoundError:
            messagebox.showerror(
                "Error",
                f"❌ Executable not found:\n{executable_path}\n\nPlease compile the filters first."
            )
        except subprocess.CalledProcessError:
            messagebox.showerror(
                "Error",
                "❌ Processing failed.\n\nEnsure the input is a valid 24-bit BMP file."
            )
        except Exception as e:
            messagebox.showerror("Error", f"❌ Unexpected error:\n{e}")


# ===== APPLICATION ENTRY POINT =====
if __name__ == "__main__":
    root = TkinterDnD.Tk()
    app = ImageProcessingApp(root)
    root.mainloop()
