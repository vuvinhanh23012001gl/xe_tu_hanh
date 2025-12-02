from app.global_obj import queue_flask_send_esp32,queue_flask_receive_esp32,log
from app.config import PORT_WEBSOCKET_ESP32,HOST_WEBSOCKET_ESP32,PING_INTERVAL_WEBSOCKET_ESP32,PING_TIMEOUT_WEBSOCKET_ESP32
import websockets
from queue import Empty
import asyncio
import json

connected_clients = set()
async def handler(websocket):
    connected_clients.add(websocket)
    print("ESP32 connected:", websocket.remote_address)
    try:
        async for message in websocket:
            # print("Message from ESP32:", message)
            queue_flask_receive_esp32.put(message)
            log.info(message)
    except websockets.ConnectionClosed:
        print("ESP32 disconnected unexpectedly")
    finally:
        connected_clients.discard(websocket)
        print("ESP32 connection removed:", websocket.remote_address)

# Gửi dữ liệu sang ESP32
# ------------------------------
async def send_to_esp32(msg):
    # 🔥 Chuyển dict thành JSON trước khi gửi
    if isinstance(msg, dict):
        msg = json.dumps(msg)

    # 🔥 Nếu là int, float… cũng ép thành string
    if not isinstance(msg, (str, bytes)):
        msg = str(msg)

    to_remove = set()
    for client in connected_clients:
        try:
            await client.send(msg)
        except websockets.ConnectionClosed:
            to_remove.add(client)

    connected_clients.difference_update(to_remove)


async def push_to_esp32():
    while True:
        try:
            msg = queue_flask_send_esp32.get_nowait()
            await send_to_esp32(msg)
        except Empty:
            await asyncio.sleep(0.1)

async def ws_server():
    async with websockets.serve(handler, HOST_WEBSOCKET_ESP32, PORT_WEBSOCKET_ESP32, ping_interval=PING_INTERVAL_WEBSOCKET_ESP32, ping_timeout=PING_TIMEOUT_WEBSOCKET_ESP32):
        print("WebSocket server started on port 5001")
        asyncio.create_task(push_to_esp32())
        await asyncio.Future()  # chạy forever
