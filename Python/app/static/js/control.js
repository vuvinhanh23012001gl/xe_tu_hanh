const socket = io("/", { transports: ["websocket"] });

// --- realtime ESP32 ---
socket.on("status_esp32", (data) => {
    if (typeof data === "string") {
        data = JSON.parse(data);
    }

    const logDateSelect = document.getElementById("log-date");
    const viewer = document.getElementById("log-viewer");

    // Kiểm tra: nếu không chọn file hoặc danh sách file rỗng → hiển thị realtime
    if (!logDateSelect || !logDateSelect.value) {
        viewer.innerHTML = `<pre>${JSON.stringify(data, null, 2)}</pre>`;
        updateESP32Data(data);
        return;
    }

    // Nếu đã chọn file log → không hiển thị realtime
});

// --- Hàm cập nhật dữ liệu ESP32 lên DOM ---
function updateESP32Data(data) {
    // MODE radio
    let modeValue = "";
    switch(data.MODE){
        case 0: modeValue = "aroud"; break;
        case 1: modeValue = "on-aroud"; break;
        case 2: modeValue = "control"; break;
        default: return;
    }
    const radioToCheck = document.querySelector(`input[name="mode"][value="${modeValue}"]`);
    if(radioToCheck) radioToCheck.checked = true;

    // Line sensors
    document.getElementById("line1-status").textContent = data.LINE_1;
    document.getElementById("line2-status").textContent = data.LINE_2;
    document.getElementById("line3-status").textContent = data.LINE_3;
    document.getElementById("line4-status").textContent = data.LINE_4;
    document.getElementById("line5-status").textContent = data.LINE_5;

    // IR sensor
    document.getElementById("ir-status").textContent =
        data.IR_STATE === 0 ? "Có vật cản" : "Không có vật cản";

    // Distance
    const distanceElem = document.getElementById("distance-cm");
    if(distanceElem) distanceElem.textContent = data.DISTANCE_CM + " cm";
}

// --- radio mode ---
document.querySelectorAll('input[name="mode"]').forEach(radio => {
    radio.addEventListener('change', () => {
        const mode = document.querySelector('input[name="mode"]:checked').value;
        console.log("Mode selected:", mode);
         socket.emit("mode_change", { mode: mode });
    });
});

// --- DOM Loaded ---
document.addEventListener("DOMContentLoaded", () => {
    loadLogDateList();   // Tải danh sách file log
    setupLogViewer();    // Gán sự kiện change cho select
    setupDirButtons(); // Gán sự kiện cho nút điều hướng 
    
});

// --- load danh sách log ---
async function loadLogDateList() {
    try {
        const res = await fetch("/api/logs/list");
        const files = await res.json();

        const select = document.getElementById("log-date");
        if (!select) return;

        select.innerHTML = `<option value="">-- Chọn ngày --</option>`;

        if (files.length === 0) {
            // Danh sách rỗng → luôn hiển thị realtime
            updateESP32Data({MODE: 0, LINE_1:0, LINE_2:0, LINE_3:0, LINE_4:0, LINE_5:0, IR_STATE:1, DISTANCE_CM:0});
        }

        files.forEach(file => {
            select.innerHTML += `<option value="${file}">${file}</option>`;
        });

    } catch (err) {
        console.error("Lỗi loadLogDateList:", err);
    }
}

// --- gán sự kiện select log-date ---
function setupLogViewer() {
    const select = document.getElementById("log-date");
    const viewer = document.getElementById("log-viewer");
    if (!select || !viewer) return;

    select.addEventListener("change", async function () {
        const file = this.value;

        if (!file) {
            viewer.innerHTML = "<p>Hiển thị dữ liệu realtime ESP32</p>";
            return;
        }

        try {
            const res = await fetch(`/api/logs/read?file=${file}`);
            const text = await res.text();
            viewer.innerHTML = `<pre>${text}</pre>`;
        } catch (err) {
            viewer.innerHTML = "<p style='color:red'>Không đọc được file log!</p>";
            console.error("Lỗi đọc log:", err);
        }
    });
}

const dirState = {
    up: 0,
    down: 0,
    left: 0,
    right: 0
};

function setupDirButtons() {
    document.querySelectorAll(".dir-btn").forEach(btn => {
        const dir = btn.dataset.dir;

        // Khi giữ nút (chuột)
        btn.addEventListener("mousedown", () => {
            if (dirState[dir] !== 1) {
                dirState[dir] = 1;
                socket.emit("car_control", { dir: dir, state: 1 });
                console.log("SEND:", dir, 1);
            }
        });

        // Khi thả nút (chuột)
        btn.addEventListener("mouseup", () => {
            if (dirState[dir] !== 0) {
                dirState[dir] = 0;
                socket.emit("car_control", { dir: dir, state: 0 });
                console.log("SEND:", dir, 0);
            }
        });

        // Hỗ trợ cảm ứng
        btn.addEventListener("touchstart", (e) => {
            e.preventDefault();
            if (dirState[dir] !== 1) {
                dirState[dir] = 1;
                socket.emit("car_control", { dir: dir, state: 1 });
                console.log("SEND:", dir, 1);
            }
        });

        btn.addEventListener("touchend", (e) => {
            e.preventDefault();
            if (dirState[dir] !== 0) {
                dirState[dir] = 0;
                socket.emit("car_control", { dir: dir, state: 0 });
                console.log("SEND:", dir, 0);
            }
        });
    });

    // Trường hợp kéo chuột ra ngoài vòng → cũng tắt toàn bộ
    document.addEventListener("mouseup", () => {
        for (let key in dirState) {
            if (dirState[key] === 1) {
                dirState[key] = 0;
                socket.emit("car_control", { dir: key, state: 0 });
                console.log("SEND:", key, 0);
            }
        }
    });
}