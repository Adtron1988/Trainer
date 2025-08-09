import tkinter as tk
from tkinter import ttk
from tkinter import messagebox
import serial
import serial.tools.list_ports
import threading
import time
import re

class TempControlApp:
    def __init__(self, root):
        self.root = root
        self.root.title("89C52 Temperature Monitor")
        self.root.geometry("400x250")

        self.serial_port = None
        self.is_connected = False
        self.thread = None

        # --- Style ---
        style = ttk.Style()
        style.configure("TLabel", font=("Helvetica", 12))
        style.configure("TButton", font=("Helvetica", 10))
        style.configure("Big.TLabel", font=("Helvetica", 24, "bold"))

        # --- Frames ---
        connection_frame = ttk.Frame(root, padding="10")
        connection_frame.pack(fill='x')

        data_frame = ttk.Frame(root, padding="10")
        data_frame.pack(fill='both', expand=True)

        # --- Connection UI ---
        self.port_label = ttk.Label(connection_frame, text="Serial Port:")
        self.port_label.pack(side='left', padx=5)

        self.port_variable = tk.StringVar()
        self.port_combobox = ttk.Combobox(connection_frame, textvariable=self.port_variable, state='readonly')
        self.port_combobox.pack(side='left', padx=5)
        self.refresh_ports()

        self.connect_button = ttk.Button(connection_frame, text="Connect", command=self.toggle_connection)
        self.connect_button.pack(side='left', padx=5)

        # --- Data Display UI ---
        self.temp_label = ttk.Label(data_frame, text="Current Temperature:", style="TLabel")
        self.temp_label.pack(pady=(10,0))
        self.temp_value = ttk.Label(data_frame, text="-- °C", style="Big.TLabel")
        self.temp_value.pack(pady=(0,10))

        self.setpoint_label = ttk.Label(data_frame, text="Setpoint:", style="TLabel")
        self.setpoint_label.pack(pady=5)
        self.setpoint_value = ttk.Label(data_frame, text="-- °C", style="TLabel")
        self.setpoint_value.pack()

        self.root.protocol("WM_DELETE_WINDOW", self.on_closing)

    def refresh_ports(self):
        ports = [port.device for port in serial.tools.list_ports.comports()]
        self.port_combobox['values'] = ports
        if ports:
            self.port_variable.set(ports[0])

    def toggle_connection(self):
        if self.is_connected:
            self.disconnect()
        else:
            self.connect()

    def connect(self):
        port = self.port_variable.get()
        if not port:
            messagebox.showerror("Connection Error", "No serial port selected.")
            return

        try:
            self.serial_port = serial.Serial(port, 9600, timeout=1)
            self.is_connected = True
            self.connect_button.config(text="Disconnect")
            self.thread = threading.Thread(target=self.read_serial_data)
            self.thread.daemon = True
            self.thread.start()
            print(f"Connected to {port}")
        except serial.SerialException as e:
            messagebox.showerror("Connection Error", f"Failed to connect to {port}:\n{e}")

    def disconnect(self):
        if self.serial_port and self.serial_port.is_open:
            self.serial_port.close()
        self.is_connected = False
        self.connect_button.config(text="Connect")
        self.temp_value.config(text="-- °C")
        self.setpoint_value.config(text="-- °C")
        print("Disconnected")

    def read_serial_data(self):
        # Uncomment the line below in main.c to enable this feature
        # sprintf(buffer, "Temp:%d,Set:%d\r\n", current_temperature, setpoint_temperature);
        # uart_print(buffer);

        while self.is_connected:
            try:
                line = self.serial_port.readline().decode('utf-8').strip()
                if line:
                    print(f"Received: {line}")
                    # Use regex to parse "Temp:XX,Set:YY"
                    match = re.search(r"Temp:(\d+),Set:(\d+)", line)
                    if match:
                        temp = match.group(1)
                        setpoint = match.group(2)
                        self.root.after(0, self.update_gui, temp, setpoint)
            except (serial.SerialException, TypeError):
                # This can happen if the device is unplugged
                self.root.after(0, self.disconnect)
                break
            except UnicodeDecodeError:
                # Ignore corrupted data
                pass
            time.sleep(0.1)

    def update_gui(self, temp, setpoint):
        self.temp_value.config(text=f"{temp} °C")
        self.setpoint_value.config(text=f"{setpoint} °C")

    def on_closing(self):
        self.disconnect()
        self.root.destroy()

if __name__ == "__main__":
    root = tk.Tk()
    app = TempControlApp(root)
    root.mainloop()
