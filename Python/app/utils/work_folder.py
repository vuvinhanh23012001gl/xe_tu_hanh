class Folder:
    def __init__(self):
        print("Đây là làm việc với Folder")
        pass
    def list_files(self, path):
        import os
        return os.listdir(path)
