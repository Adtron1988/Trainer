import tkinter as tk
from tkinter import ttk, messagebox
import serial
import serial.tools.list_ports
import threading
import time

class TempControllerGUI:
    def __init__(self, master):
        self.master = master
        master.title("Temperature Controller GUI")
        master.geometry("350x250")
        master.protocol("WM_DELETE_WINDOW", self.on_closing)

        self.serial_port = None
        self.is_running = False
        self.read_thread = None

        # --- Style ---
        style = ttk.Style()
        style.configure("TLabel", font=("Helvetica", 12))
        style.configure("TButton", font=("Helvetica", 10))
        style.configure("Header.TLabel", font=("Helvetica", 14, "bold"))

        # --- Frame for connection ---
        conn_frame = ttk.LabelFrame(master, text="Connection", padding="10")
        conn_frame.pack(fill="x", padx=10, pady=5)

        self.port_label = ttk.Label(conn_frame, text="Port:")
        self.port_label.pack(side="left", padx=5)

        self.ports_combobox = ttk.Combobox(conn_frame, state="readonly")
        self.ports_combobox.pack(side="left", fill="x", expand=True, padx=5)

        self.connect_button = ttk.Button(conn_frame, text="Connect", command=self.toggle_connection)
        self.connect_button.pack(side="left", padx=5)

        # --- Frame for data display ---
        data_frame = ttk.LabelFrame(master, text="Live Data", padding="10")
        data_frame.pack(fill="x", padx=10, pady=5)

        self.temp_label = ttk.Label(data_frame, text="Temperature: --°C", style="Header.TLabel")
        self.temp_label.pack(pady=5)

        self.heater_label = ttk.Label(data_frame, text="Heater Status: ---")
        self.heater_label.pack(pady=5)

        self.setpoint_label = ttk.Label(data_frame, text="Current Setpoint: --°C")
        self.setpoint_label.pack(pady=5)

        # --- Frame for control ---
        control_frame = ttk.LabelFrame(master, text="Control", padding="10")
        control_frame.pack(fill="x", padx=10, pady=5)

        self.setpoint_entry = ttk.Entry(control_frame, width=10)
        self.setpoint_entry.pack(side="left", padx=5)

        self.setpoint_button = ttk.Button(control_frame, text="Update Setpoint", command=self.send_setpoint, state="disabled")
        self.setpoint_button.pack(side="left", padx=5)

        self.find_serial_ports()

    def find_serial_ports(self):
        ports = [port.device for port in serial.tools.list_ports.comports()]
        self.ports_combobox['values'] = ports
        if ports:
            self.ports_combobox.current(0)

    def toggle_connection(self):
        if self.serial_port and self.serial_port.is_open:
            self.disconnect_serial()
        else:
            self.connect_serial()

    def connect_serial(self):
        port = self.ports_combobox.get()
        if not port:
            messagebox.showerror("Connection Error", "No serial port selected.")
            return

        try:
            self.serial_port = serial.Serial(port, 9600, timeout=1)
            self.is_running = True
            self.read_thread = threading.Thread(target=self.read_from_port)
            self.read_thread.daemon = True
            self.read_thread.start()
            self.connect_button.config(text="Disconnect")
            self.setpoint_button.config(state="normal")
            print(f"Connected to {port}")
        except serial.SerialException as e:
            messagebox.showerror("Connection Error", f"Failed to connect to {port}:\n{e}")
            self.serial_port = None

    def disconnect_serial(self):
        if self.serial_port and self.serial_port.is_open:
            self.is_running = False
            if self.read_thread:
                self.read_thread.join(timeout=1)
            self.serial_port.close()
            self.connect_button.config(text="Connect")
            self.setpoint_button.config(state="disabled")
            print("Disconnected.")
            # Reset labels
            self.temp_label.config(text="Temperature: --°C")
            self.heater_label.config(text="Heater Status: ---")
            self.setpoint_label.config(text="Current Setpoint: --°C")


    def read_from_port(self):
        while self.is_running:
            try:
                line = self.serial_port.readline().decode('utf-8').strip()
                if line:
                    print(f"Received: {line}")
                    self.master.after(0, self.update_gui, line)
            except (serial.SerialException, UnicodeDecodeError):
                # This can happen if the device is disconnected
                self.master.after(0, self.disconnect_serial)
                break
            time.sleep(0.1)

    def update_gui(self, data_line):
        # Expected format: "TEMP:25,HEATER:1,SET:75"
        parts = data_line.split(',')
        if len(parts) == 3:
            try:
                temp_str = parts[0].split(':')[1]
                heater_str = parts[1].split(':')[1]
                set_str = parts[2].split(':')[1]

                self.temp_label.config(text=f"Temperature: {temp_str}°C")
                heater_status = "ON" if heater_str == '1' else "OFF"
                self.heater_label.config(text=f"Heater Status: {heater_status}")
                self.setpoint_label.config(text=f"Current Setpoint: {set_str}°C")
            except IndexError:
                print(f"Could not parse line: {data_line}")


    def send_setpoint(self):
        new_setpoint = self.setpoint_entry.get()
        if not new_setpoint.isdigit():
            messagebox.showwarning("Invalid Input", "Setpoint must be a number.")
            return

        if self.serial_port and self.serial_port.is_open:
            command = f"SET={new_setpoint}\n"
            self.serial_port.write(command.encode('utf-8'))
            print(f"Sent: {command.strip()}")
            self.setpoint_entry.delete(0, tk.END)
        else:
            messagebox.showerror("Error", "Not connected to a serial port.")

    def on_closing(self):
        self.disconnect_serial()
        self.master.destroy()


if __name__ == "__main__":
    root = tk.Tk()
    gui = TempControllerGUI(root)
    root.mainloop()
