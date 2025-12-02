from flask import Blueprint,render_template
import webbrowser
home_bp = Blueprint("home_html", __name__)
@home_bp.route("/")  # route trang chính
def index():
    return render_template("index.html")  # trả HTML
def open_browser():
    """Hàm này dùng để tự động bật web sau khi mở phần mềm """
    webbrowser.open("http://127.0.0.1:5000", new=2)  # new =2 mở tab mới nếu có thể

