import queue
from .utils.work_folder import Folder
from .utils.save_log import SimpleLog
log = SimpleLog(base_folder="log_software", name="xe_tu_hanh")
folder_instance = Folder()
queue_flask_send_esp32 = queue.Queue(maxsize=200)
queue_flask_receive_esp32 = queue.Queue(maxsize=200)
queue_flask_send_client = queue.Queue(maxsize=200)
queue_flask_receive_client = queue.Queue(maxsize=200)
