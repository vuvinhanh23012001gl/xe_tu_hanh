from flask import Blueprint, jsonify, request
import os
log_inf = Blueprint("log_inf", __name__)
LOG_PATH = "log_software" 
@log_inf.route("/api/logs/list", methods=["GET"])
def list_logs():
    print("vaoo day r")
    if not os.path.exists(LOG_PATH):
        return jsonify([])
    files = [f for f in os.listdir(LOG_PATH) if f.endswith(".txt")]
    files.sort(reverse=True)
    return jsonify(files)

@log_inf.route("/api/logs/read", methods=["GET"])
def read_log():
    file = request.args.get("file")
    if not file:
        return "Missing file parameter", 400

    path = os.path.join(LOG_PATH, file)
    if not os.path.exists(path):
        return "File not found", 404

    with open(path, "r", encoding="utf-8") as f:
        return f.read()
