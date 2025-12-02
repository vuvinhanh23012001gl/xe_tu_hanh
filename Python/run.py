# run.py
from app import create_app
from app.config import PORT_SOCKETIO,HOST_FLASK
app,socketio = create_app()
if __name__ == "__main__":
    socketio.run(app, host= HOST_FLASK, port= PORT_SOCKETIO)
