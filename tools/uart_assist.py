import queue
import threading
import tkinter as tk
from tkinter import ttk, scrolledtext

import serial
from serial.tools import list_ports

BAUDS = ("1200", "4800", "9600", "19200", "38400", "57600")


class Assist:
    def __init__(self, root):
        self.root = root
        self.ser = None
        self.q = queue.Queue()
        root.title("串口助手 - 实验七 串口通讯")

        top = ttk.Frame(root)
        top.pack(fill="x", padx=8, pady=6)
        ttk.Label(top, text="端口").pack(side="left")
        ports = [p.device for p in list_ports.comports()] or ["COM9"]
        self.port = ttk.Combobox(top, values=ports, width=8, state="readonly")
        self.port.set("COM9" if "COM9" in ports else ports[0])
        self.port.pack(side="left", padx=4)
        ttk.Label(top, text="波特率").pack(side="left")
        self.baud = ttk.Combobox(top, values=BAUDS, width=8, state="readonly")
        self.baud.set("9600")
        self.baud.pack(side="left", padx=4)
        self.baud.bind("<<ComboboxSelected>>", self.change_baud)
        self.btn = ttk.Button(top, text="打开串口", command=self.toggle)
        self.btn.pack(side="left", padx=8)
        self.status = ttk.Label(top, text="未打开")
        self.status.pack(side="left")

        mid = ttk.Frame(root)
        mid.pack(fill="x", padx=8)
        self.entry = ttk.Entry(mid)
        self.entry.pack(side="left", fill="x", expand=True)
        self.entry.bind("<Return>", lambda e: self.send())
        self.addspace = tk.BooleanVar(value=True)
        ttk.Checkbutton(mid, text="末尾补空格终止符", variable=self.addspace).pack(side="left", padx=4)
        ttk.Button(mid, text="发送", command=self.send).pack(side="left")
        ttk.Button(mid, text="清空", command=self.clear).pack(side="left", padx=4)

        ttk.Label(root, text="发送窗口").pack(anchor="w", padx=8)
        self.tx = scrolledtext.ScrolledText(root, height=8, state="disabled")
        self.tx.pack(fill="both", expand=True, padx=8)
        ttk.Label(root, text="接收窗口").pack(anchor="w", padx=8)
        self.rx = scrolledtext.ScrolledText(root, height=8, state="disabled")
        self.rx.pack(fill="both", expand=True, padx=8, pady=(0, 8))

        root.protocol("WM_DELETE_WINDOW", self.on_close)
        root.after(50, self.poll)

    def toggle(self):
        if self.ser:
            self.ser.close()
            self.ser = None
            self.btn.config(text="打开串口")
            self.status.config(text="已关闭")
        else:
            try:
                self.ser = serial.Serial(self.port.get(), int(self.baud.get()), timeout=0.05)
            except serial.SerialException as e:
                self.status.config(text="打开失败: %s" % e)
                return
            threading.Thread(target=self.read_loop, daemon=True).start()
            self.btn.config(text="关闭串口")
            self.status.config(text="已打开 %s @ %s" % (self.port.get(), self.baud.get()))

    def change_baud(self, _):
        if self.ser:
            self.ser.baudrate = int(self.baud.get())
            self.status.config(text="已打开 %s @ %s" % (self.port.get(), self.baud.get()))

    def read_loop(self):
        while self.ser:
            try:
                data = self.ser.read(64)
            except serial.SerialException:
                break
            if data:
                self.q.put(data)

    def poll(self):
        try:
            while True:
                data = self.q.get_nowait()
                self.append(self.rx, data.decode("ascii", errors="replace").replace(" ", " \n"))
        except queue.Empty:
            pass
        self.root.after(50, self.poll)

    def send(self):
        if not self.ser:
            self.status.config(text="未打开串口")
            return
        text = self.entry.get()
        if not text:
            return
        if self.addspace.get() and not text.endswith(" "):
            text += " "
        self.ser.write(text.encode("ascii", errors="replace"))
        self.append(self.tx, text + "\n")
        self.entry.delete(0, "end")

    def clear(self):
        for w in (self.tx, self.rx):
            w.config(state="normal")
            w.delete("1.0", "end")
            w.config(state="disabled")

    def append(self, widget, text):
        widget.config(state="normal")
        widget.insert("end", text)
        widget.see("end")
        widget.config(state="disabled")

    def on_close(self):
        if self.ser:
            self.ser.close()
        self.root.destroy()


if __name__ == "__main__":
    root = tk.Tk()
    Assist(root)
    root.mainloop()