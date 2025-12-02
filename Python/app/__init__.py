from flask import Flask
import threading
import asyncio
app = Flask(__name__)
def create_app():
    app.config['SECRET_KEY'] = 'secret!'
    from .routers import home_bp,open_browser, thread_html, ws_server,socketio,log_inf
    app.register_blueprint(home_bp)
    app.register_blueprint(log_inf)
    threading.Timer(1, open_browser).start()
    threading.Thread(target=lambda: asyncio.run(ws_server()), daemon=True).start()
    thread_html.start()
    return app,socketio



   

