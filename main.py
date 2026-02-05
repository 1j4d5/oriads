import ctypes
import os
import sys


if hasattr(sys, '_MEIPASS'):
    # When running as a PyInstaller EXE, _MEIPASS is the extraction folder
    project_dir = sys._MEIPASS
else:
    # When running as a normal script in development
    project_dir = os.path.dirname(os.path.abspath(__file__))

# Change the working directory to ensure relative paths in C++ work
os.chdir(project_dir)

MB_ICONERROR = 0x00000010

def set_app_id():
    
    try:
        shell32 = ctypes.windll.shell32
        # SAGE GREEN REFERENCE BTW BAHAHAHAHA
        app_id = "Sage.NeuralInterface.Production.V107" 
        shell32.SetCurrentProcessExplicitAppUserModelID(app_id)
        print(f"Successfully set AppID to: {app_id}")
    except Exception as e:
        print(f"Failed to set AppID: {e}")

def show_error(title, message):
    ctypes.windll.user32.MessageBoxW(0, str(message), str(title), MB_ICONERROR)

dll_path = os.path.join(project_dir, "app.dll")
subfolder_path = os.path.join(project_dir, "webView2")
loader_path = os.path.join(subfolder_path, "WebView2Loader.dll")

if not os.path.exists(dll_path):
    show_error("File Error", f"Missing: app.dll\nSearch Path: {dll_path}")
    sys.exit(1)

if not os.path.exists(loader_path):
    show_error("Dependency Error", f"Missing: WebView2Loader.dll\nSearch Path: {loader_path}")
    sys.exit(1)

try:
    set_app_id()

    os.add_dll_directory(subfolder_path)
    
    lib = ctypes.CDLL(dll_path)
    print("Successfully loaded app.dll")
    
    lib.run_webview()
except Exception as e:
    show_error("Runtime Error", f"An error occurred during execution:\n\n{e}")