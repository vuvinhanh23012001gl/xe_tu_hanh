
from flask_socketio import SocketIO
from queue import Full 
from app import app
import threading
import time
from app.global_obj import queue_flask_send_esp32,queue_flask_receive_esp32


socketio = SocketIO(app, cors_allowed_origins="*",
                    async_mode="threading")
OPEN_THREAD_HTML = True

def stream_html():
    print("Mở luồng soket HTML")
    while(OPEN_THREAD_HTML):
        try:
            if queue_flask_receive_esp32.qsize() > 0:
                msg = queue_flask_receive_esp32.get(timeout=1)
                socketio.emit("status_esp32", msg, namespace="/")
        except:
            pass
        time.sleep(0.1)

@socketio.on("connect", namespace="/status_html")
def handle_connect():
     print("🔥 Web client connected:")

@socketio.on("mode_change")
def handle_mode_change(data):
    # print("📥 Mode from client:", data)
    mode = data.get("mode")
    # print("🔄 Changing mode to:", mode)
    if mode is not None:
        command = {"MODE":mode}
        try:
            queue_flask_send_esp32.put(command)
        except Full:
            print("⚠️ Queue to ESP32 is full. Command not sent.")
        # print("📤 Sent to ESP32:", command)
    
@socketio.on("car_control")
def handle_car_control(data):
    """
    data dạng:
    {
        "dir": "up" | "down" | "left" | "right",
        "state": 1 | 0
    }
    """
    dir = data.get("dir")
    state = data.get("state")
    print(f"📥 Car control from client: dir={dir}, state={state}")
    # Chỉ chấp nhận khi hợp lệ
    if dir in ["up", "down", "left", "right"] and state in [0, 1]:
        command = {
            "CMD": dir,
            "STATE": state
        }

        try:
            queue_flask_send_esp32.put(command)
            print("📤 Sent to ESP32:", command)
        except Full:
            print("⚠️ Queue to ESP32 is full. Control command not sent.")
    else:
        print("⚠️ Invalid control data:", data)
thread_html =threading.Thread(target=stream_html,name = "stream_html",daemon=True)
