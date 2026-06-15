#!/usr/bin/env python3
"""
FBX Python Bindings 配置构建工具
提供图形界面配置构建参数、安装依赖、构建和生成 .pyi 类型存根。
"""
import os
import sys
import subprocess
import platform
import threading
import tkinter as tk
from tkinter import ttk, filedialog, messagebox

# ── 路径常量 ──────────────────────────────────────────────
ROOT_DIR = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
BUILD_DIR = os.path.join(ROOT_DIR, 'build')
DIST_DIR = os.path.join(BUILD_DIR, 'Distrib', 'site-packages')
PYTHONBINDINGS = os.path.join(ROOT_DIR, 'PythonBindings.py')

# ── 可用模块 ──────────────────────────────────────────────
MODULES = [
    "Python3_x64", "Python3_x86",
    "Python2_x64", "Python2_x86",
    "Python2_ucs4_x64", "Python2_ucs4_x86",
    "Python2_ub", "Python3_ub",
]


# ══════════════════════════════════════════════════════════
#  Core Logic
# ══════════════════════════════════════════════════════════

def get_python_list():
    """探测系统中可用的 Python 解释器。"""
    candidates = []
    # 从 PATH 中查找
    for exe in ['python3', 'python']:
        try:
            r = subprocess.run([exe, '-c',
                                'import sys; print(f"{sys.version_info.major}.{sys.version_info.minor}"); print(sys.executable)'],
                               capture_output=True, text=True, timeout=5)
            if r.returncode == 0:
                lines = r.stdout.strip().splitlines()
                if len(lines) >= 2:
                    candidates.append((lines[0], lines[1]))
        except Exception:
            pass

    # Windows 常见安装路径
    if platform.system() == 'Windows':
        for ver in range(13, 8, -1):
            for path in [
                f'C:/Program Files/Python{ver}/python.exe',
                f'C:/Users/{os.getenv("USERNAME")}/AppData/Local/Programs/Python/Python{ver}/python.exe',
            ]:
                if os.path.exists(path):
                    try:
                        r = subprocess.run([path, '-c',
                                            'import sys; print(f"{sys.version_info.major}.{sys.version_info.minor}")'],
                                           capture_output=True, text=True, timeout=5)
                        if r.returncode == 0:
                            ver_str = r.stdout.strip()
                            if (ver_str, path) not in candidates:
                                candidates.append((ver_str, path))
                    except Exception:
                        pass

    return candidates


def detect_msvc():
    """探测 Visual Studio 版本。"""
    if platform.system() != 'Windows':
        return None, None

    vs_map = {
        '2022': ('VS170COMNTOOLS', 'vc143'),
        '2019': ('VS160COMNTOOLS', 'vc142'),
        '2017': ('VS150COMNTOOLS', 'vc141'),
    }
    for year, (env_var, vc_ver) in vs_map.items():
        if os.getenv(env_var):
            return year, vc_ver
    return None, None


def run_build(python_exe, module, buildsip, test, doc, log_callback):
    """运行 PythonBindings.py 构建。"""
    env = os.environ.copy()
    cmd = [python_exe, PYTHONBINDINGS, module]
    if buildsip:
        cmd.append('buildsip')
    if test:
        cmd.append('test')
    if doc:
        cmd.append('doc')

    log_callback(f">> {' '.join(cmd)}\n")
    log_callback(f">> FBXSDK_ROOT={env.get('FBXSDK_ROOT', '(not set)')}\n")
    log_callback(f">> SIP_ROOT={env.get('SIP_ROOT', '(not set)')}\n")

    process = subprocess.Popen(
        cmd,
        stdout=subprocess.PIPE,
        stderr=subprocess.STDOUT,
        text=True,
        bufsize=1,
        env=env,
        cwd=ROOT_DIR,
    )

    for line in process.stdout:
        log_callback(line)

    process.wait()
    if process.returncode == 0:
        log_callback("\n✅ 构建成功\n")
    else:
        log_callback(f"\n❌ 构建失败 (返回码 {process.returncode})\n")

    return process.returncode


def run_stubgen(python_exe, module, log_callback):
    """用 mypy stubgen 从已编译模块生成 .pyi。"""
    # 确定目标目录
    import re
    dst_folder = re.sub(r'Python[0-9]+_', 'Python' + module.replace('Python', '')[:2], module)
    sdk_lib_dir = os.path.join(DIST_DIR, 'fbx')
    sdk_lib_dir_dst = os.path.join(sdk_lib_dir, dst_folder)
    target_dirs = [d for d in [sdk_lib_dir_dst, sdk_lib_dir] if os.path.isdir(d)]

    if not target_dirs:
        log_callback("❌ 未找到构建产物目录，请先构建\n")
        return False

    target_dir = target_dirs[0]
    site_packages = os.path.dirname(os.path.dirname(target_dir))

    log_callback(f">> 正在从 {target_dir} 生成 .pyi...\n")

    # 确保 mypy 已安装
    r = subprocess.run([python_exe, '-m', 'pip', 'install', 'mypy'],
                       capture_output=True, text=True)
    log_callback(r.stdout)

    # 运行 stubgen
    # stubgen 需要包在 sys.path 中
    cmd = [
        python_exe, '-m', 'mypy', 'stubgen',
        '-m', 'fbx',
        '--output', target_dir,
    ]
    env = os.environ.copy()
    env['PYTHONPATH'] = site_packages

    process = subprocess.Popen(
        cmd,
        stdout=subprocess.PIPE,
        stderr=subprocess.STDOUT,
        text=True,
        bufsize=1,
        env=env,
        cwd=ROOT_DIR,
    )

    for line in process.stdout:
        log_callback(line)
    process.wait()

    # 检查生成的 .pyi
    pyi_path = os.path.join(target_dir, 'fbx.pyi')
    if os.path.exists(pyi_path):
        log_callback(f"\n✅ .pyi 已生成: {pyi_path}\n")
        return True
    else:
        log_callback(f"\n❌ .pyi 未找到 (预期位置: {pyi_path})\n")
        return False


def install_deps(python_exe, log_callback):
    """安装构建和开发依赖。"""
    deps = ['mypy']
    log_callback(f">> 安装依赖: {' '.join(deps)}\n")

    for dep in deps:
        r = subprocess.run(
            [python_exe, '-m', 'pip', 'install', dep],
            capture_output=True, text=True, timeout=120
        )
        log_callback(r.stdout)
        if r.stderr:
            log_callback(r.stderr)
        if r.returncode == 0:
            log_callback(f"  ✅ {dep} 安装成功\n")
        else:
            log_callback(f"  ❌ {dep} 安装失败\n")


# ══════════════════════════════════════════════════════════
#  Tkinter UI
# ══════════════════════════════════════════════════════════

class FbxConfigApp:
    def __init__(self, root):
        self.root = root
        root.title("FBX Python Bindings 构建配置工具")
        root.geometry("780x680")
        root.minsize(600, 500)

        # ── 变量 ──
        self.fbxsdk_root = tk.StringVar(value=os.getenv('FBXSDK_ROOT', ''))
        self.sip_root = tk.StringVar(value=os.getenv('SIP_ROOT', ''))
        self.python_exe = tk.StringVar()
        self.module = tk.StringVar(value='Python3_x64')
        self.build_sip = tk.BooleanVar(value=True)
        self.run_test = tk.BooleanVar(value=False)
        self.run_doc = tk.BooleanVar(value=False)

        # 探测 Python
        py_list = get_python_list()
        if py_list:
            self.python_exe.set(py_list[0][1])
        else:
            self.python_exe.set(sys.executable)
        self.py_list = py_list

        # 探测 VS
        vs_year, vs_ver = detect_msvc()
        self.vs_info = f"Visual Studio {vs_year} ({vs_ver})" if vs_year else "未检测到 Visual Studio"

        # ── 构建 UI ──
        self._build_ui()
        self._log("就绪。请配置路径后点击构建。\n")

    def _build_ui(self):
        main_frame = ttk.Frame(self.root, padding="12")
        main_frame.pack(fill=tk.BOTH, expand=True)

        # ── 路径配置区 ──
        path_frame = ttk.LabelFrame(main_frame, text="路径配置", padding="8")
        path_frame.pack(fill=tk.X, pady=(0, 8))

        def make_path_row(parent, label, var, browse_cmd):
            row = ttk.Frame(parent)
            row.pack(fill=tk.X, pady=3)
            ttk.Label(row, text=label, width=16).pack(side=tk.LEFT)
            entry = ttk.Entry(row, textvariable=var)
            entry.pack(side=tk.LEFT, fill=tk.X, expand=True, padx=(4, 4))
            ttk.Button(row, text="浏览…", command=browse_cmd).pack(side=tk.RIGHT)

        make_path_row(path_frame, "FBXSDK_ROOT", self.fbxsdk_root,
                      lambda: self._browse_dir('FBXSDK_ROOT 目录', self.fbxsdk_root))
        make_path_row(path_frame, "SIP_ROOT", self.sip_root,
                      lambda: self._browse_dir('SIP 源码目录', self.sip_root))

        # ── 构建配置区 ──
        cfg_frame = ttk.LabelFrame(main_frame, text="构建配置", padding="8")
        cfg_frame.pack(fill=tk.X, pady=(0, 8))

        # Python 解释器
        py_row = ttk.Frame(cfg_frame)
        py_row.pack(fill=tk.X, pady=3)
        ttk.Label(py_row, text="Python 解释器", width=16).pack(side=tk.LEFT)
        self.py_combo = ttk.Combobox(
            py_row, textvariable=self.python_exe, width=60,
            values=[p[1] for p in self.py_list] if self.py_list else []
        )
        self.py_combo.pack(side=tk.LEFT, fill=tk.X, expand=True, padx=(4, 4))

        # 模块选择
        mod_row = ttk.Frame(cfg_frame)
        mod_row.pack(fill=tk.X, pady=3)
        ttk.Label(mod_row, text="目标模块", width=16).pack(side=tk.LEFT)
        self.mod_combo = ttk.Combobox(
            mod_row, textvariable=self.module, width=30,
            values=MODULES, state='readonly'
        )
        self.mod_combo.pack(side=tk.LEFT, padx=(4, 4))

        # 选项复选框
        opt_row = ttk.Frame(cfg_frame)
        opt_row.pack(fill=tk.X, pady=3)
        ttk.Checkbutton(opt_row, text="构建 SIP (buildsip)", variable=self.build_sip).pack(side=tk.LEFT, padx=(0, 12))
        ttk.Checkbutton(opt_row, text="运行测试 (test)", variable=self.run_test).pack(side=tk.LEFT, padx=(0, 12))
        ttk.Checkbutton(opt_row, text="生成文档 (doc)", variable=self.run_doc).pack(side=tk.LEFT)

        # VS 信息
        ttk.Label(cfg_frame, text=f"检测: {self.vs_info}",
                  foreground='gray').pack(anchor=tk.W, pady=(4, 0))

        # ── 操作按钮区 ──
        btn_frame = ttk.Frame(main_frame)
        btn_frame.pack(fill=tk.X, pady=(0, 8))

        ttk.Button(btn_frame, text="安装依赖", command=self.on_install_deps).pack(side=tk.LEFT, padx=(0, 6))
        ttk.Button(btn_frame, text="构建", command=self.on_build).pack(side=tk.LEFT, padx=(0, 6))
        ttk.Button(btn_frame, text="生成 .pyi 存根", command=self.on_stubgen).pack(side=tk.LEFT, padx=(0, 6))
        ttk.Button(btn_frame, text="清空日志", command=self.clear_log).pack(side=tk.RIGHT)

        # ── 日志输出区 ──
        log_frame = ttk.LabelFrame(main_frame, text="输出日志", padding="4")
        log_frame.pack(fill=tk.BOTH, expand=True)

        self.log_text = tk.Text(log_frame, wrap=tk.WORD, height=18,
                                font=('Consolas', 9), bg='#1e1e1e', fg='#d4d4d4',
                                insertbackground='white')
        scrollbar = ttk.Scrollbar(log_frame, command=self.log_text.yview)
        self.log_text.configure(yscrollcommand=scrollbar.set)
        scrollbar.pack(side=tk.RIGHT, fill=tk.Y)
        self.log_text.pack(fill=tk.BOTH, expand=True)

        # 颜色标签
        self.log_text.tag_configure('error', foreground='#f44747')
        self.log_text.tag_configure('success', foreground='#4ec9b0')
        self.log_text.tag_configure('info', foreground='#569cd6')

    # ── 辅助方法 ──

    def _browse_dir(self, title, var):
        d = filedialog.askdirectory(title=title)
        if d:
            var.set(d)

    def _log(self, msg):
        """向日志输出区追加文本（线程安全）。"""
        def append():
            self.log_text.insert(tk.END, msg)
            self.log_text.see(tk.END)
        self.root.after(0, append)

    def clear_log(self):
        self.log_text.delete(1.0, tk.END)

    def _validate(self):
        """检查基本配置是否完整。"""
        fbxsdk = self.fbxsdk_root.get().strip()
        if not fbxsdk or not os.path.isdir(fbxsdk):
            messagebox.showerror("配置错误", "请设置有效的 FBXSDK_ROOT 目录")
            return False
        py = self.python_exe.get().strip()
        if not py or not os.path.exists(py):
            messagebox.showerror("配置错误", "请选择有效的 Python 解释器")
            return False
        return True

    def _set_env(self):
        """从 UI 更新环境变量。"""
        env = os.environ.copy()
        env['FBXSDK_ROOT'] = self.fbxsdk_root.get().strip()
        if self.sip_root.get().strip():
            env['SIP_ROOT'] = self.sip_root.get().strip()
        return env

    # ── 按钮回调 ──

    def on_install_deps(self):
        py = self.python_exe.get().strip()
        if not py:
            messagebox.showerror("错误", "请先选择 Python 解释器")
            return
        self._log(f">> 开始安装依赖 (Python: {py})\n")
        t = threading.Thread(target=install_deps, args=(py, self._log), daemon=True)
        t.start()

    def on_build(self):
        if not self._validate():
            return
        py = self.python_exe.get().strip()
        mod = self.module.get()
        buildsip = self.build_sip.get()
        test = self.run_test.get()
        doc = self.run_doc.get()

        # 设置环境变量
        os.environ['FBXSDK_ROOT'] = self.fbxsdk_root.get().strip()
        if self.sip_root.get().strip():
            os.environ['SIP_ROOT'] = self.sip_root.get().strip()

        self._log(f"🚀 开始构建 (模块: {mod})\n")
        self._log(f"   Python: {py}\n")
        self._log(f"   buildsip={buildsip} test={test} doc={doc}\n")

        t = threading.Thread(
            target=run_build, args=(py, mod, buildsip, test, doc, self._log),
            daemon=True
        )
        t.start()

    def on_stubgen(self):
        py = self.python_exe.get().strip()
        mod = self.module.get()
        if not py:
            messagebox.showerror("错误", "请先选择 Python 解释器")
            return
        self._log(f">> 开始生成 .pyi 类型存根...\n")
        t = threading.Thread(
            target=run_stubgen, args=(py, mod, self._log),
            daemon=True
        )
        t.start()


# ══════════════════════════════════════════════════════════
#  Entry
# ══════════════════════════════════════════════════════════

def main():
    root = tk.Tk()
    app = FbxConfigApp(root)

    # 尝试设置更好的 Tk 风格
    try:
        style = ttk.Style()
        style.theme_use('vista')
    except Exception:
        pass

    root.mainloop()


if __name__ == '__main__':
    main()
