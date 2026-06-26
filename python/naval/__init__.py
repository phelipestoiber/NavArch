import sys
import os

# Em Windows (Python 3.8+), adiciona as pastas de DLLs do compilador ao path do loader
if sys.platform == "win32":
    added = False
    current_dir = os.path.dirname(os.path.abspath(__file__))
    possible_caches = [
        os.path.join(current_dir, "../../build/Release/CMakeCache.txt"),
        os.path.join(current_dir, "../../build/Debug/CMakeCache.txt"),
        os.path.join(current_dir, "../../build/CMakeCache.txt"),
    ]
    for cache_path in possible_caches:
        abs_cache = os.path.abspath(cache_path)
        if os.path.exists(abs_cache):
            try:
                with open(abs_cache, "r", encoding="utf-8") as f:
                    for line in f:
                        if line.startswith("CMAKE_CXX_COMPILER:FILEPATH="):
                            compiler_path = line.split("=", 1)[1].strip()
                            compiler_dir = os.path.dirname(compiler_path)
                            if os.path.exists(compiler_dir):
                                os.add_dll_directory(compiler_dir)
                                added = True
                                break
            except Exception:
                pass
        if added:
            break
            
    if not added:
        # Fallback: escaneia o PATH
        for path in os.environ.get("PATH", "").split(os.pathsep):
            if os.path.isdir(path):
                if any(os.path.exists(os.path.join(path, f)) for f in ["libstdc++-6.dll", "libgcc_s_seh-1.dll", "g++.exe"]):
                    try:
                        os.add_dll_directory(path)
                    except Exception:
                        pass

# Encontra dinamicamente a pasta de build dos bindings pybind11
current_dir = os.path.dirname(os.path.abspath(__file__))
# Caminhos prováveis para o arquivo compilado .pyd/.so
possible_paths = [
    os.path.join(current_dir, "../../build/Release/bindings"),
    os.path.join(current_dir, "../../build/Debug/bindings"),
    os.path.join(current_dir, "../../build/bindings"),
]

imported = False
for path in possible_paths:
    abs_path = os.path.abspath(path)
    if os.path.exists(abs_path):
        if abs_path not in sys.path:
            sys.path.append(abs_path)
        try:
            import _naval
            imported = True
            break
        except ImportError:
            continue

if not imported:
    # Tentativa de import direto caso já esteja no path global do sistema
    try:
        import _naval
        imported = True
    except ImportError as e:
        raise ImportError(
            f"Nao foi possivel importar o kernel C++ '_naval'. "
            f"Certifique-se de compilar o projeto com 'cmake --build'. Erro: {e}"
        )

# Exportações do kernel C++
Hull = _naval.Hull
generate_wigley = _naval.generate_wigley

class Ship:
    def __init__(self, name: str):
        self.name = name
        self.hull = None

    def load_hull(self, filepath: str):
        self.hull = Hull()
        return self.hull.load_from_stl(filepath)
