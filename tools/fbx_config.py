#!/usr/bin/env python3
"""
FBX Python Bindings 配置构建工具 (PySide6)

支持 Python 2 / Python 3 双目标构建、依赖安装、.pyi 存根生成。
"""
import os, sys, platform, re, subprocess, json, textwrap, shlex
from pathlib import Path

from PySide6.QtWidgets import (
    QApplication, QMainWindow, QWidget, QVBoxLayout, QHBoxLayout,
    QFormLayout, QGroupBox, QPushButton, QLabel, QLineEdit,
    QComboBox, QCheckBox, QTextEdit, QTabWidget, QFileDialog,
    QMessageBox, QProgressBar, QFrame, QStatusBar, QMenuBar,
)
from PySide6.QtCore import Qt, QProcess, QProcessEnvironment, Signal
from PySide6.QtGui import (
    QAction, QFont, QTextCursor, QSyntaxHighlighter,
    QTextCharFormat, QColor, QPalette,
)

# ── Constants ────────────────────────────────────────────
ROOT_DIR = Path(__file__).resolve().parent.parent
BUILD_DIR = ROOT_DIR / 'build'
DIST_DIR = BUILD_DIR / 'Distrib' / 'site-packages'
PYTHONBINDINGS = ROOT_DIR / 'PythonBindings.py'

MODULES = [
    "Python3_x64", "Python3_x86",
    "Python2_x64", "Python2_x86",
    "Python2_ucs4_x64", "Python2_ucs4_x86",
    "Python2_ub", "Python3_ub",
]

CONFIG_FILE = ROOT_DIR / 'fbx_config.json'


# ══════════════════════════════════════════════════════════
#  Log Highlighting
# ══════════════════════════════════════════════════════════

class LogHighlighter(QSyntaxHighlighter):
    def __init__(self, parent):
        super().__init__(parent)
        self.fmts = {}
        for name, color, bold in [
            ('error',   '#f44747', True),
            ('success', '#4ec9b0', False),
            ('info',    '#569cd6', False),
            ('cmd',     '#dcdcaa', False),
            ('dim',     '#6a9955', False),
        ]:
            f = QTextCharFormat()
            f.setForeground(QColor(color))
            if bold:
                f.setFontWeight(QFont.Bold)
            self.fmts[name] = f

    def highlightBlock(self, text):
        if not text:
            return
        if any(w in text for w in ('❌', 'ERROR', 'Error', '失败', '错误', 'fatal')):
            self.setFormat(0, len(text), self.fmts['error'])
        elif any(w in text for w in ('✅', 'SUCCESS', '成功')):
            self.setFormat(0, len(text), self.fmts['success'])
        elif text.startswith('>>'):
            self.setFormat(0, len(text), self.fmts['cmd'])


# ══════════════════════════════════════════════════════════
#  Python Detection
# ══════════════════════════════════════════════════════════

def _probe_python(path):
    """Return (major, minor, executable) or None."""
    try:
        r = subprocess.run([str(path), '-c',
            'import sys; v=sys.version_info; print(f"{v.major}.{v.minor}\n{sys.executable}")'],
            capture_output=True, text=True, timeout=5)
        if r.returncode != 0:
            return None
        lines = r.stdout.strip().splitlines()
        if len(lines) < 2:
            return None
        ver = lines[0].strip()
        exe = lines[1].strip()
        parts = ver.split('.')
        return (int(parts[0]), int(parts[1]), exe)
    except Exception:
        return None


def detect_python_interpreters():
    """Detect Python interpreters via PATH, registry, and common paths."""
    seen = set()
    result = []

    def add_if_new(exe):
        if exe and exe not in seen:
            seen.add(exe)
            probe = _probe_python(exe)
            if probe:
                result.append(probe)

    # 1. From PATH
    for name in ['python3', 'python2', 'python']:
        try:
            r = subprocess.run([name, '-c',
                'import sys; v=sys.version_info; print(v.major, v.minor, sep="."); print(sys.executable)'],
                capture_output=True, text=True, timeout=5)
            if r.returncode == 0:
                lines = r.stdout.strip().splitlines()
                if len(lines) >= 2:
                    add_if_new(lines[1].strip())
        except Exception:
            pass

    # 1b. Always include the current running interpreter
    add_if_new(sys.executable)

    # 2. Windows: Registry (most reliable for installed Pythons)
    if platform.system() == 'Windows':
        import winreg
        for hkey, hkey_name in [(winreg.HKEY_LOCAL_MACHINE, 'HKLM'),
                                  (winreg.HKEY_CURRENT_USER, 'HKCU')]:
            for core_key in [r'SOFTWARE\Python\PythonCore',
                             r'SOFTWARE\Python\PythonCore-64',
                             r'SOFTWARE\Wow6432Node\Python\PythonCore']:
                try:
                    key = winreg.OpenKey(hkey, core_key)
                    i = 0
                    while True:
                        try:
                            ver = winreg.EnumKey(key, i)
                            try:
                                install_key = winreg.OpenKey(key, f'{ver}\\InstallPath')
                                exe_path = winreg.QueryValueEx(install_key, '')[0]
                                exe = os.path.join(exe_path, 'python.exe')
                                if os.path.exists(exe):
                                    add_if_new(os.path.normpath(exe))
                                exew = os.path.join(exe_path, 'pythonw.exe')
                                if os.path.exists(exew):
                                    add_if_new(os.path.normpath(exew))
                            except (OSError, FileNotFoundError):
                                pass
                            i += 1
                        except OSError:
                            break
                except FileNotFoundError:
                    pass

        # 3. Windows: Python Launcher (fallback)
        for pyflag in ['-2', '-3']:
            try:
                r = subprocess.run(['py', pyflag, '-c',
                    'import sys; v=sys.version_info; print(v.major, v.minor, sep="."); print(sys.executable)'],
                    capture_output=True, text=True, timeout=5)
                if r.returncode == 0:
                    lines = r.stdout.strip().splitlines()
                    if len(lines) >= 2:
                        add_if_new(lines[1].strip())
            except Exception:
                pass

        # 4. Common install paths (fallback)
        for ver in range(14, 6, -1):
            for base in [
                f'C:/Program Files/Python{ver}',
                f'C:/Program Files/Python3{ver}',
                str(Path.home() / 'AppData' / 'Local' / 'Programs' / 'Python' / f'Python{ver}'),
                str(Path.home() / 'AppData' / 'Local' / 'Programs' / 'Python' / f'Python3{ver}'),
            ]:
                p = Path(base) / 'python.exe'
                if p.exists():
                    add_if_new(str(p.resolve()))

    return result


# Shared VS version mapping (future-proof: add new years here)
VS_YEARS = {
    '2026': ('vs2026', 'vc180', 'VS180COMNTOOLS'),
    '2025': ('vs2025', 'vc170', 'VS170COMNTOOLS'),
    '2024': ('vs2024', 'vc170', 'VS170COMNTOOLS'),
    '2023': ('vs2023', 'vc170', 'VS170COMNTOOLS'),
    '2022': ('vs2022', 'vc143', 'VS170COMNTOOLS'),
    '2019': ('vs2019', 'vc142', 'VS160COMNTOOLS'),
    '2017': ('vs2017', 'vc141', 'VS150COMNTOOLS'),
    '2015': ('vs2015', 'vc140', 'VS140COMNTOOLS'),
}

def detect_vs():
    """Detect Visual Studio via vswhere.exe, then fall back to environment variables.
    Uses non-BuildTools-first sorting to prefer full VS editions over BuildTools.
    Returns (vs_year, vc_ver) or (None, None)."""
    if platform.system() != 'Windows':
        return None, None

    # 1. vswhere.exe — enumerate all installations, prefer non-BuildTools
    for root in [r'C:\Program Files (x86)\Microsoft Visual Studio\Installer',
                 r'C:\Program Files\Microsoft Visual Studio\Installer']:
        vswhere = Path(root) / 'vswhere.exe'
        if vswhere.exists():
            try:
                r = subprocess.run([str(vswhere), '-format', 'json',
                                    '-products', '*'],
                                   capture_output=True, text=True, timeout=15)
                if r.returncode == 0:
                    import json
                    data = json.loads(r.stdout)
                    # Sort: non-BuildTools first (Community, Professional, Enterprise before BuildTools)
                    data.sort(key=lambda x:
                        1 if 'BuildTools' in x.get('catalog', {}).get('productDisplayName', '') else 0)
                    for inst in data:
                        ver_str = inst.get('installationVersion', '')
                        major = ver_str.split('.')[0] if ver_str else ''
                        rev = {'17': '2022', '16': '2019', '15': '2017'}
                        year = rev.get(major)
                        if not year and major.isdigit():
                            year = str(2010 + int(major))
                        if year and year in VS_YEARS:
                            return year, VS_YEARS[year][1]
            except Exception:
                pass

    # 2. Environment variables (sorted by year descending)
    for year in sorted(VS_YEARS.keys(), reverse=True):
        vs, vc, env_var = VS_YEARS[year]
        if os.getenv(env_var):
            return year, vc

    # 3. Registry (VS SxS)
    try:
        import winreg
        key = winreg.OpenKey(winreg.HKEY_LOCAL_MACHINE,
                             r'SOFTWARE\Microsoft\VisualStudio\SxS\VS7')
        i = 0
        while True:
            try:
                ver, path, t = winreg.EnumValue(key, i)
                major = ver.split('.')[0]
                if os.path.isdir(path):
                    rev = {'17': '2022', '16': '2019', '15': '2017', '14': '2015'}
                    year = rev.get(major)
                    if year and year in VS_YEARS:
                        return year, VS_YEARS[year][1]
                i += 1
            except WindowsError:
                break
    except Exception:
        pass

    return None, None


def module_to_major(module):
    """Return the required Python major version for a module name."""
    m = re.match(r'Python(\d)', module)
    return int(m.group(1)) if m else 3


def interpreter_label(major, minor, path):
    """Human-readable interpreter label."""
    py_ver = f"Python {major}.{minor}"
    bits = " (32-bit)" if "86" in path else ""
    return f"{py_ver}{bits}  —  {path}"


def _text_to_path(text):
    """Extract the executable path from a combo display text or raw path."""
    text = text.strip()
    if '  —  ' in text:
        text = text.split('  —  ')[-1].strip()
    return text


# ══════════════════════════════════════════════════════════
#  Build Worker
# ══════════════════════════════════════════════════════════

class LoggingProcess(QProcess):
    """QProcess subclass that emits stdout lines as signals."""
    out_line = Signal(str)
    done = Signal(int)

    def __init__(self, parent=None):
        super().__init__(parent)
        self.setProcessChannelMode(QProcess.MergedChannels)
        self.readyReadStandardOutput.connect(self._on_stdout)
        self.finished.connect(lambda code: self.done.emit(code))

    def _on_stdout(self):
        data = self.readAllStandardOutput().data().decode('utf-8', errors='replace')
        self.out_line.emit(data)

    def run(self, cmd, cwd=None, env=None):
        self.out_line.emit(f">> {' '.join(shlex.quote(str(c)) if ' ' in str(c) else str(c) for c in cmd)}\n")
        if env:
            self.setProcessEnvironment(env)
        if cwd:
            self.setWorkingDirectory(str(cwd))
        self.start(cmd[0], cmd[1:])


# ══════════════════════════════════════════════════════════
#  Main Window
# ══════════════════════════════════════════════════════════

class FbxConfigWindow(QMainWindow):
    def __init__(self):
        super().__init__()
        self.setWindowTitle("FBX Python Bindings 配置构建工具")
        self.setMinimumSize(960, 720)
        self.resize(1140, 800)

        self._workers = []
        self._interpreters = []  # (major, minor, path)

        self._build_ui()
        self._load_config()
        self._detect_environment()
        self._log("就绪。请配置路径后点击构建。\n")

    # ── UI ────────────────────────────────────────────────

    def _build_ui(self):
        central = QWidget()
        self.setCentralWidget(central)
        layout = QVBoxLayout(central)
        layout.setSpacing(8)
        layout.setContentsMargins(12, 12, 12, 12)

        tabs = QTabWidget()
        layout.addWidget(tabs, stretch=1)

        # Tab 1: 构建配置
        self._build_config_tab(tabs)
        # Tab 2: 构建 & 存根
        self._build_build_tab(tabs)
        # Tab 3: 关于
        self._build_about_tab(tabs)

        # Log area
        log_g = QGroupBox("输出日志")
        layout.addWidget(log_g, stretch=2)
        log_l = QVBoxLayout(log_g)
        self.log_output = QTextEdit()
        self.log_output.setReadOnly(True)
        self.log_output.setFont(QFont('Consolas', 9))
        self.log_output.setStyleSheet("""
            QTextEdit {
                background-color: #1e1e1e; color: #d4d4d4;
                border: 1px solid #333; padding: 6px;
            }""")
        self._highlighter = LogHighlighter(self.log_output.document())
        log_l.addWidget(self.log_output)

        # Status bar
        sb = QStatusBar()
        self.setStatusBar(sb)
        self.status_label = QLabel("就绪")
        sb.addWidget(self.status_label, 1)
        self.progress = QProgressBar()
        self.progress.setMaximumWidth(200)
        self.progress.setMaximumHeight(16)
        self.progress.hide()
        sb.addPermanentWidget(self.progress)

        # Menu
        self._build_menu()

    # ── Config Tab ────────────────────────────────────────

    def _build_config_tab(self, tabs):
        tab = QWidget()
        tabs.addTab(tab, "⚙ 构建配置")
        layout = QVBoxLayout(tab)
        layout.setSpacing(12)

        # -- SDK Paths --
        pg = QGroupBox("SDK 路径")
        f = QFormLayout(pg)

        self.fbxsdk_edit = QLineEdit(placeholderText="例如: D:/FBX SDK/2020.2.1")
        b = QPushButton("浏览…")
        b.clicked.connect(lambda: self._browse_dir("选择 FBX SDK 目录", self.fbxsdk_edit))
        h = QHBoxLayout(); h.addWidget(self.fbxsdk_edit, 1); h.addWidget(b)
        f.addRow("FBXSDK_ROOT:", h)

        self.sip_edit = QLineEdit(placeholderText="SIP 源码目录 (使用 buildsip 时需要)")
        b = QPushButton("浏览…")
        b.clicked.connect(lambda: self._browse_dir("选择 SIP 源码目录", self.sip_edit))
        h = QHBoxLayout(); h.addWidget(self.sip_edit, 1); h.addWidget(b)
        f.addRow("SIP_ROOT:", h)
        layout.addWidget(pg)

        # -- Python Interpreters --
        pyg = QGroupBox("Python 解释器 (构建目标)")
        pyf = QFormLayout(pyg)

        def make_interpreter_row(form, label, combo_attr, browse_attr):
            """Create an editable combo box with a browse button for a Python interpreter row."""
            row = QHBoxLayout()
            combo = QComboBox()
            combo.setEditable(True)
            combo.setMinimumWidth(400)
            combo.setPlaceholderText("选择或输入 Python 解释器路径，或点击浏览…")
            combo.setInsertPolicy(QComboBox.NoInsert)
            setattr(self, combo_attr, combo)
            row.addWidget(combo, 1)
            btn = QPushButton("浏览…")
            btn.clicked.connect(lambda: self._browse_python(combo))
            setattr(self, browse_attr, btn)
            row.addWidget(btn)
            form.addRow(label, row)

        make_interpreter_row(pyf, "Python 2 解释器:", 'py2_combo', 'py2_browse_btn')
        make_interpreter_row(pyf, "Python 3 解释器:", 'py3_combo', 'py3_browse_btn')

        detect_py_btn = QPushButton("🔍 重新探测 Python")
        detect_py_btn.clicked.connect(self._detect_python)
        pyf.addRow("", detect_py_btn)

        layout.addWidget(pyg)

        # -- Build Options --
        og = QGroupBox("构建选项")
        ol = QVBoxLayout(og)

        mr = QHBoxLayout()
        mr.addWidget(QLabel("目标模块:"))
        self.mod_combo = QComboBox()
        self.mod_combo.addItems(MODULES)
        self.mod_combo.setCurrentText('Python3_x64')
        self.mod_combo.currentTextChanged.connect(self._on_module_changed)
        mr.addWidget(self.mod_combo, 1)

        # Module version indicator
        self.module_ver_label = QLabel()
        self.module_ver_label.setStyleSheet("font-weight: bold; padding: 2px 8px; border-radius: 3px;")
        mr.addWidget(self.module_ver_label)
        ol.addLayout(mr)

        self.buildsip_cb = QCheckBox("构建 SIP (buildsip) — 需要 SIP_ROOT")
        self.buildsip_cb.setChecked(True)
        ol.addWidget(self.buildsip_cb)

        self.test_cb = QCheckBox("运行测试 (test)")
        ol.addWidget(self.test_cb)

        self.doc_cb = QCheckBox("生成文档 (doc) — 仅 Windows")
        ol.addWidget(self.doc_cb)

        vs_year, vs_vc = detect_vs()
        vs_lbl = QLabel(f"🖥 Visual Studio {vs_year} ({vs_vc})" if vs_year else "🖥 Visual Studio: 未检测到")
        vs_lbl.setStyleSheet("color: #888; padding-left: 4px;")
        ol.addWidget(vs_lbl)

        layout.addWidget(og)
        layout.addStretch()

    # ── Build Tab ─────────────────────────────────────────

    def _build_build_tab(self, tabs):
        tab = QWidget()
        tabs.addTab(tab, "▶ 构建 & 存根")
        layout = QVBoxLayout(tab)
        layout.setSpacing(12)

        ag = QGroupBox("操作")
        al = QVBoxLayout(ag)

        # Dependencies
        dr = QHBoxLayout()
        dr.addWidget(QLabel("预构建:"))
        self.build_wfb_btn = QPushButton("🔨 构建 winflexbison")
        self.build_wfb_btn.clicked.connect(self._build_winflexbison)
        dr.addWidget(self.build_wfb_btn)
        dr.addStretch()
        al.addLayout(dr)

        al.addWidget(QFrame(frameShape=QFrame.HLine, frameShadow=QFrame.Sunken))

        # Build + Stubgen
        br = QHBoxLayout()
        br.setSpacing(12)

        build_btn = QPushButton("▶ 构建")
        build_btn.setMinimumHeight(40)
        build_btn.setStyleSheet("""
            QPushButton {
                background-color: #0e639c; color: white;
                font-size: 14px; font-weight: bold;
                padding: 8px 32px; border-radius: 4px;
            }
            QPushButton:hover { background-color: #1177bb; }
            QPushButton:pressed { background-color: #094771; }
        """)
        build_btn.clicked.connect(self._do_build)
        br.addWidget(build_btn)

        stop_btn = QPushButton("⏹ 停止")
        stop_btn.setMinimumHeight(40)
        stop_btn.clicked.connect(self._stop_worker)
        br.addWidget(stop_btn)

        br.addStretch()

        stubgen_btn = QPushButton("查看 .pyi 存根")
        stubgen_btn.setMinimumHeight(40)
        stubgen_btn.clicked.connect(self._do_stubgen)
        br.addWidget(stubgen_btn)

        al.addLayout(br)
        al.addWidget(QLabel("构建过程将在后台运行，日志实时显示。", styleSheet="color:#888;font-style:italic;"))
        layout.addWidget(ag)

        # Summary
        sg = QGroupBox("当前配置摘要")
        sl = QVBoxLayout(sg)
        self.summary_text = QTextEdit()
        self.summary_text.setReadOnly(True)
        self.summary_text.setMaximumHeight(110)
        self.summary_text.setFont(QFont('Consolas', 9))
        sl.addWidget(self.summary_text)
        layout.addWidget(sg)
        layout.addStretch()

        tab.installEventFilter(self)

    def _build_about_tab(self, tabs):
        tab = QWidget()
        tabs.addTab(tab, "ℹ 关于")
        layout = QVBoxLayout(tab)
        layout.setAlignment(Qt.AlignCenter)
        info = QLabel(textwrap.dedent("""\
            <h2>FBX Python Bindings 配置构建工具</h2>
            <p>版本 2020.3.1</p>
            <hr>
            <p>基于 <b>PythonBindings.py</b> 的 SIP 4 构建系统</p>
            <p>支持 Python 2.7 / Python 3.x 双目标构建</p>
            <p>集成 <b>SIP 4 -y 标志</b> 在构建时自动生成 .pyi 类型存根</p>
            <hr>
            <p style="color:#888;">
            构建依赖: Python 2.7 / 3.x, Visual Studio (Windows), GCC (Linux), Clang (macOS)<br>
            FBX SDK 2020.2.x, SIP 4.19.x
            </p>
        """))
        info.setWordWrap(True)
        info.setAlignment(Qt.AlignCenter)
        layout.addWidget(info)
        layout.addStretch()

    def eventFilter(self, obj, event):
        if event.type() == event.Type.Show:
            self._update_summary()
        return super().eventFilter(obj, event)

    # ── Menu ──────────────────────────────────────────────

    def _build_menu(self):
        mb = self.menuBar()
        fm = mb.addMenu("文件")
        fm.addAction("保存配置", self._save_config)
        fm.addAction("加载配置", self._load_config)
        fm.addSeparator()
        fm.addAction("退出", self.close)

        tm = mb.addMenu("工具")
        tm.addAction("探测环境", self._detect_environment)
        tm.addAction("清空日志", lambda: self.log_output.clear())

    # ── Helpers ───────────────────────────────────────────

    def _browse_dir(self, title, edit):
        d = QFileDialog.getExistingDirectory(self, title, edit.text() or str(ROOT_DIR))
        if d:
            edit.setText(d)

    def _log(self, msg):
        c = self.log_output.textCursor()
        c.movePosition(QTextCursor.End)
        c.insertText(msg)
        self.log_output.setTextCursor(c)
        self.log_output.ensureCursorVisible()

    def _update_summary(self):
        py2 = self._get_interpreter(2)
        py3 = self._get_interpreter(3)
        lines = [
            f"FBXSDK_ROOT: {self.fbxsdk_edit.text() or '(未设置)'}",
            f"SIP_ROOT:    {self.sip_edit.text() or '(未设置)'}",
            f"Python 2:    {py2 or '(未选择)'}",
            f"Python 3:    {py3 or '(未选择)'}",
            f"模块:        {self.mod_combo.currentText()}",
            f"BuildSIP:    {self.buildsip_cb.isChecked()}  Test: {self.test_cb.isChecked()}  Doc: {self.doc_cb.isChecked()}",
        ]
        self.summary_text.setPlainText('\n'.join(lines))

    def _on_module_changed(self, module):
        major = module_to_major(module)
        if major == 2:
            self.module_ver_label.setText("🐍 Python 2")
            self.module_ver_label.setStyleSheet(
                "font-weight: bold; padding: 2px 8px; border-radius: 3px; background-color: #2d4a2d; color: #8bc34a;")
        else:
            self.module_ver_label.setText("🐍 Python 3")
            self.module_ver_label.setStyleSheet(
                "font-weight: bold; padding: 2px 8px; border-radius: 3px; background-color: #1a3a5c; color: #4fc3f7;")

    # ── Config Persistence ────────────────────────────────

    def _save_config(self):
        cfg = {
            'fbxsdk_root':   self.fbxsdk_edit.text(),
            'sip_root':      self.sip_edit.text(),
            'python2':       self.py2_combo.currentData() or _text_to_path(self.py2_combo.currentText()),
            'python3':       self.py3_combo.currentData() or _text_to_path(self.py3_combo.currentText()),
            'module':        self.mod_combo.currentText(),
            'buildsip':      self.buildsip_cb.isChecked(),
            'test':          self.test_cb.isChecked(),
            'doc':           self.doc_cb.isChecked(),
        }
        try:
            with open(CONFIG_FILE, 'w') as f:
                json.dump(cfg, f, indent=2)
            self.status_label.setText("配置已保存")
        except Exception as e:
            QMessageBox.warning(self, "保存失败", str(e))

    def _load_config(self):
        self.fbxsdk_edit.setText(os.getenv('FBXSDK_ROOT', ''))
        self.sip_edit.setText(os.getenv('SIP_ROOT', ''))
        if not CONFIG_FILE.exists():
            return
        try:
            with open(CONFIG_FILE) as f:
                cfg = json.load(f)
            self.fbxsdk_edit.setText(cfg.get('fbxsdk_root', ''))
            self.sip_edit.setText(cfg.get('sip_root', ''))
            self.mod_combo.setCurrentText(cfg.get('module', 'Python3_x64'))
            self.buildsip_cb.setChecked(cfg.get('buildsip', True))
            self.test_cb.setChecked(cfg.get('test', False))
            self.doc_cb.setChecked(cfg.get('doc', False))
            # Restore interpreter selections (will match on _detect_python)
            self._saved_py2 = cfg.get('python2', '')
            self._saved_py3 = cfg.get('python3', '')
        except Exception:
            pass

    # ── Environment Detection ─────────────────────────────

    def _detect_environment(self):
        self.status_label.setText("探测环境中…")
        self._detect_python()

        vs_year, vs_vc = detect_vs()
        if vs_year:
            self._log(f"✅ 检测到 Visual Studio {vs_year} ({vs_vc})\n")
        else:
            self._log("ℹ️ 未检测到 Visual Studio (构建可能需要手动设置 vcvars)\n")

        fbxsdk = self.fbxsdk_edit.text()
        if fbxsdk and Path(fbxsdk).is_dir():
            self._log(f"✅ FBXSDK_ROOT: {fbxsdk}\n")
        else:
            self._log("⚠️ FBXSDK_ROOT 未设置或目录不存在\n")

        self.status_label.setText("环境探测完成")

    def _browse_python(self, combo):
        """Open file dialog to select a Python interpreter and add it to the combo."""
        path, _ = QFileDialog.getOpenFileName(
            self, "选择 Python 解释器", "",
            "Python (python.exe;pythonw.exe);;所有文件 (*)")
        if not path:
            return
        # Probe the version
        try:
            r = subprocess.run([path, '-c',
                'import sys; v=sys.version_info; print(f"{v.major}.{v.minor}")'],
                capture_output=True, text=True, timeout=5)
            if r.returncode == 0:
                ver = r.stdout.strip()
            else:
                ver = "?"
        except Exception:
            ver = "?"
        bits = " (32-bit)" if "86" in path else ""
        label = f"Python {ver}{bits}  —  {path}"
        # Add to combo (avoid duplicates)
        for i in range(combo.count()):
            if combo.itemData(i) == path:
                combo.setCurrentIndex(i)
                return
        combo.insertItem(0, label, path)
        combo.setCurrentIndex(0)

    def _detect_python(self):
        self._interpreters = detect_python_interpreters()
        # Preserve manually added entries: save current text
        py2_text = self.py2_combo.currentText()
        py3_text = self.py3_combo.currentText()
        py2_data = self.py2_combo.currentData()
        py3_data = self.py3_combo.currentData()

        self.py2_combo.clear()
        self.py3_combo.clear()

        saved_py2 = getattr(self, '_saved_py2', '')
        saved_py3 = getattr(self, '_saved_py3', '')

        py2_match = -1
        py3_match = -1

        for major, minor, path in self._interpreters:
            label = interpreter_label(major, minor, path)
            combo = self.py2_combo if major == 2 else self.py3_combo
            combo.addItem(label, path)
            idx = combo.count() - 1
            if major == 2 and (path == saved_py2 or path == py2_text or path == py2_data):
                py2_match = idx
            if major == 3 and (path == saved_py3 or path == py3_text or path == py3_data):
                py3_match = idx

        # Restore selection: detected match first, then saved config, then manual text
        if py2_match >= 0:
            self.py2_combo.setCurrentIndex(py2_match)
        elif saved_py2 and os.path.exists(saved_py2):
            # Saved path not in detection results — add it manually
            label = interpreter_label(2, 7, saved_py2) if 'python2' in saved_py2.lower() or 'python27' in saved_py2.lower() else f"Python  —  {saved_py2}"
            self.py2_combo.insertItem(0, label, saved_py2)
            self.py2_combo.setCurrentIndex(0)
            self._log(f"  ️ 恢复已保存的 Python 2 路径: {saved_py2}\n")
        elif py2_text and not py2_data:
            self.py2_combo.setEditText(py2_text)

        if py3_match >= 0:
            self.py3_combo.setCurrentIndex(py3_match)
        elif saved_py3 and os.path.exists(saved_py3):
            # Saved path not in detection results — add it manually
            label = interpreter_label(3, 9, saved_py3) if 'python3' in saved_py3.lower() or 'python39' in saved_py3.lower() else f"Python  —  {saved_py3}"
            self.py3_combo.insertItem(0, label, saved_py3)
            self.py3_combo.setCurrentIndex(0)
            self._log(f"  ️ 恢复已保存的 Python 3 路径: {saved_py3}\n")
        elif py3_text and not py3_data:
            self.py3_combo.setEditText(py3_text)

        py2_count = sum(1 for m, mi, p in self._interpreters if m == 2)
        py3_count = sum(1 for m, mi, p in self._interpreters if m == 3)
        self._log(f"✅ 探测到 Python 2 × {py2_count}, Python 3 × {py3_count}\n")

        if py2_count == 0:
            self._log("⚠️ 未找到 Python 2 解释器。Python 2 模块需要 Python 2.7 来构建。\n")
        if py3_count == 0:
            self._log("⚠️ 未找到 Python 3 解释器\n")

    def _get_interpreter(self, major):
        """Get the configured interpreter path for a Python major version.
        Returns combo data (from dropdown) or the raw text (manually typed/browsed)."""
        combo = self.py2_combo if major == 2 else self.py3_combo
        data = combo.currentData()
        if data:
            return data
        return _text_to_path(combo.currentText()) or None

    # ── Build ─────────────────────────────────────────────

    def _stop_worker(self):
        for w in self._workers:
            if w and w.state() == QProcess.Running:
                w.kill()
                self._log("⏹ 已终止\n")
        self._worker_done(-1)

    def _worker_done(self, code):
        self.progress.hide()
        self.status_label.setText("就绪")
        self.setEnabled(True)

    def _mk_env(self):
        env = QProcessEnvironment.systemEnvironment()
        fbxsdk = self.fbxsdk_edit.text().strip()
        if fbxsdk:
            env.insert('FBXSDK_ROOT', fbxsdk)

        # SIP_ROOT: user setting first, then ext/sip as fallback
        sip = self.sip_edit.text().strip()
        if not sip:
            submodule_sip = ROOT_DIR / 'ext' / 'sip'
            if submodule_sip.is_dir():
                sip = str(submodule_sip)
                self.sip_edit.setText(sip)
        if sip:
            env.insert('SIP_ROOT', sip)

        # winflexbison: prepend to PATH if exists
        wfb = ROOT_DIR / 'ext' / 'winflexbison' / 'bin' / 'Release'
        if wfb.is_dir():
            old_path = env.value('PATH') if env.contains('PATH') else ''
            wfb_path = str(wfb)
            if wfb_path not in old_path:
                env.insert('PATH', wfb_path + ';' + old_path)

        # FBX SDK DLL path: add to PATH so the built fbx.pyd can find libfbxsdk.dll at runtime
        if fbxsdk:
            lib_dir = os.path.join(fbxsdk, 'lib')
            if os.path.isdir(lib_dir):
                available = sorted(
                    [d for d in os.listdir(lib_dir) if re.match(r'^vs\d{4}$', d)],
                    reverse=True
                )
                if available:
                    dll_dir = os.path.join(fbxsdk, 'lib', available[0], 'x64', 'Release')
                    if os.path.isdir(dll_dir):
                        old_path = env.value('PATH') if env.contains('PATH') else ''
                        if dll_dir not in old_path:
                            env.insert('PATH', dll_dir + ';' + old_path)

        # VS140COMNTOOLS / VS170COMNTOOLS — set Common7/Tools path from best available VS install
        # Use vswhere to find the actual installation (non-BuildTools preferred, must have Common7/Tools)
        vs_roots = [
            r'C:\Program Files (x86)\Microsoft Visual Studio\Installer',
            r'C:\Program Files\Microsoft Visual Studio\Installer',
        ]
        # Also check PATH for vswhere.exe
        for p in os.environ.get('PATH', '').split(';'):
            vswp = os.path.join(p, 'vswhere.exe')
            if os.path.isfile(vswp):
                d = os.path.dirname(os.path.normpath(vswp))
                if d not in vs_roots:
                    vs_roots.insert(0, d)

        vswhere_found = False
        vswhere_args = [('-format', 'json', '-products', '*'),
                        ('-latest', '-format', 'json', '-products', '*')]
        for args in vswhere_args:
            if vswhere_found:
                break
            for root in vs_roots:
                vsw = Path(root) / 'vswhere.exe'
                if vsw.exists():
                    try:
                        r = subprocess.run([str(vsw)] + list(args),
                                           capture_output=True, text=True, timeout=15)
                        if r.returncode == 0:
                            import json
                            data = json.loads(r.stdout)
                            if not data:
                                continue
                            data.sort(key=lambda x:
                                1 if 'BuildTools' in x.get('catalog', {}).get('productDisplayName', '') else 0)
                            for inst in data:
                                inst_path = inst.get('installationPath', '')
                                if inst_path:
                                    vcvars_path = os.path.join(inst_path, 'VC', 'Auxiliary', 'Build', 'vcvars64.bat')
                                    if os.path.isfile(vcvars_path):
                                        tools_path = os.path.join(inst_path, 'Common7', 'Tools')
                                        for var in ['VS170COMNTOOLS', 'VS160COMNTOOLS', 'VS150COMNTOOLS', 'VS140COMNTOOLS']:
                                            env.insert(var, tools_path)
                                        vswhere_found = True
                                        break
                    except Exception:
                        pass
                if vswhere_found:
                    break

        # Fallback: hardcoded VS 2022 Community path
        if not vswhere_found:
            for fallback in [
                r'H:\Program Files\Microsoft Visual Studio\2022\Community\Common7\Tools',
                r'C:\Program Files\Microsoft Visual Studio\2022\Community\Common7\Tools',
                r'C:\Program Files\Microsoft Visual Studio\2022\Professional\Common7\Tools',
                r'C:\Program Files\Microsoft Visual Studio\2019\Community\Common7\Tools',
            ]:
                # Verify vcvars64.bat exists in the corresponding VC directory
                vcvars_check = os.path.join(fallback, '..', '..', 'VC', 'Auxiliary', 'Build', 'vcvars64.bat')
                if os.path.isfile(vcvars_check):
                    for var in ['VS170COMNTOOLS', 'VS160COMNTOOLS', 'VS150COMNTOOLS', 'VS140COMNTOOLS']:
                        env.insert(var, fallback)
                    break

        return env

    def _do_build(self):
        fbxsdk = self.fbxsdk_edit.text().strip()
        if not fbxsdk or not Path(fbxsdk).is_dir():
            QMessageBox.critical(self, "配置错误", "请先设置有效的 FBXSDK_ROOT 目录")
            return

        module = self.mod_combo.currentText()
        major = module_to_major(module)
        py = self._get_interpreter(major)
        if not py or not Path(py).exists():
            QMessageBox.critical(self, "配置错误",
                f"模块 {module} 需要 Python {major} 解释器，\n"
                f"请先在「构建配置」标签页中选择 Python {major} 解释器路径。")
            return

        self._save_config()
        env = self._mk_env()

        buildsip = self.buildsip_cb.isChecked()
        test = self.test_cb.isChecked()
        doc = self.doc_cb.isChecked()

        self._log(f"🚀 开始构建 (模块: {module}, 解释器: Python {major})\n")
        self._log(f"   Python: {py}\n")
        self._log(f"   buildsip={buildsip}  test={test}  doc={doc}\n")

        self.progress.setRange(0, 0)
        self.progress.show()
        self.status_label.setText("构建中…")
        self.setEnabled(False)

        cmd = [py, str(PYTHONBINDINGS), module]
        if buildsip:
            cmd.append('buildsip')
        if test:
            cmd.append('test')
        if doc:
            cmd.append('doc')

        w = LoggingProcess(self)
        w.out_line.connect(self._log)
        w.done.connect(self._worker_done)
        self._workers = [x for x in self._workers if x.state() == QProcess.Running] + [w]
        w.run(cmd, cwd=ROOT_DIR, env=env)

    def _do_stubgen(self):
        module = self.mod_combo.currentText()
        major = module_to_major(module)
        py = self._get_interpreter(major)
        if not py or not Path(py).exists():
            QMessageBox.critical(self, "配置错误", f"请先在构建配置中选择 Python {major} 解释器")
            return

        # Determine the Python version string (e.g. "27", "39") from the interpreter
        py_ver = None
        try:
            r = subprocess.run([py, '-c',
                'import sys; v=sys.version_info; print(f"{v[0]}{v[1]}")'],
                capture_output=True, text=True, timeout=5)
            if r.returncode == 0:
                py_ver = r.stdout.strip()
        except Exception:
            pass
        if not py_ver:
            self._log("❌ 无法获取 Python 版本号\n")
            return

        # Build output dir: PythonBindings.py copies results to build/fbx/
        dst_folder = re.sub(r'Python[0-9]+_', f'Python{py_ver}_', module)
        target = BUILD_DIR / 'fbx'
        full_target = target / dst_folder
        if full_target.is_dir():
            site_pkgs = str(full_target)
        elif target.is_dir():
            site_pkgs = str(target)
        else:
            self._log(f"❌ 未找到构建产物目录，请先构建\n")
            return

        # SIP 4's -y flag already generates fbx.pyi during the build.
        # This is higher quality than mypy stubgen because it uses the
        # .sip specification files' type information directly.
        sip_pyi = target / 'fbx.pyi'
        if sip_pyi.is_file():
            self._log(f"✅ SIP 生成 .pyi 存根: {sip_pyi} ({sip_pyi.stat().st_size // 1024}KB, {sum(1 for _ in sip_pyi.open())} 行)\n")
            return

        self._log("⚠️ SIP 未生成 .pyi，尝试 mypy stubgen…\n")
        self._log("📦 确保 mypy 已安装…\n")
        r = subprocess.run([py, '-m', 'pip', 'install', 'mypy', '-q'],
                           capture_output=True, text=True, timeout=60)
        if r.returncode != 0:
            self._log(f"❌ mypy 安装失败: {r.stderr}\n")
            return

        self._log("🔍 生成 .pyi 类型存根…\n")

        self.progress.setRange(0, 0)
        self.progress.show()
        self.status_label.setText("生成 .pyi…")
        self.setEnabled(False)

        # Use standalone stubgen executable (python -m mypy stubgen doesn't pass
        # output-dir flags correctly in mypy 0.942).
        py_root = os.path.dirname(py)
        stubgen_exe = os.path.join(py_root, '..', 'Scripts', 'stubgen.exe')
        if not os.path.isfile(stubgen_exe):
            stubgen_exe = os.path.join(py_root, 'Scripts', 'stubgen.exe')
        if not os.path.isfile(stubgen_exe):
            stubgen_exe = 'stubgen'  # last resort: rely on PATH

        cmd = [stubgen_exe, '-m', 'fbx', '-o', str(target)]
        env = self._mk_env()

        w = LoggingProcess(self)
        w.out_line.connect(self._log)
        w.done.connect(self._worker_done)
        self._workers = [x for x in self._workers if x.state() == QProcess.Running] + [w]

        # PYTHONPATH: point to the dir containing fbx.pyd so -m fbx can be imported
        qenv = env
        old_pp = qenv.value('PYTHONPATH') if qenv.contains('PYTHONPATH') else ''
        qenv.insert('PYTHONPATH', site_pkgs + (';' + old_pp if old_pp else ''))
        w.run(cmd, cwd=ROOT_DIR, env=qenv)

    def _build_winflexbison(self):
        """Build winflexbison from source via CMake."""
        wfb_root = ROOT_DIR / 'ext' / 'winflexbison'
        if not (wfb_root / 'CMakeLists.txt').exists():
            QMessageBox.critical(self, "配置错误", "未找到 ext/winflexbison/CMakeLists.txt")
            return

        # Check if already built
        if (wfb_root / 'bin' / 'Release' / 'win_flex.exe').exists():
            self._log("✅ winflexbison 已构建: %s\n" % (wfb_root / 'bin' / 'Release'))
            return

        self._log("🔨 构建 winflexbison…\n")
        self.progress.setRange(0, 0)
        self.progress.show()
        self.status_label.setText("构建 winflexbison…")
        self.setEnabled(False)

        # Detect VS generator
        vs_year, _ = detect_vs()
        gen_map = {'2022': 'Visual Studio 17 2022', '2019': 'Visual Studio 16 2019',
                   '2017': 'Visual Studio 15 2017'}
        generator = gen_map.get(vs_year, 'Visual Studio 17 2022')

        cmake_exe = None
        for c in [r'C:\Program Files\CMake\bin\cmake.exe',
                  r'C:\Program Files (x86)\CMake\bin\cmake.exe']:
            if os.path.isfile(c):
                cmake_exe = c
                break
        if not cmake_exe:
            cmake_exe = 'cmake'

        build_dir = wfb_root / 'CMakeBuild'
        build_dir.mkdir(exist_ok=True)

        cmds = [
            (r'cmake -G "%s" "%s"' % (generator, wfb_root), build_dir),
            (r'cmake --build . --config Release --target package', build_dir),
        ]

        for cmd_str, cwd in cmds:
            w = LoggingProcess(self)
            w.out_line.connect(self._log)
            w.done.connect(lambda code, c=cmd_str: self._log("  exit code %d: %s\n" % (code, c)))
            self._workers = [x for x in self._workers if x.state() == QProcess.Running] + [w]
            w.run(cmd_str, cwd=str(cwd))

        # Chain: run cmake configure, then build, then done
        self._log("  Generator: %s\n" % generator)
        self._run_cmake(cmake_exe, generator, wfb_root, build_dir)

    def _run_cmake(self, cmake_exe, generator, src_dir, build_dir):
        """Run cmake configure + build sequentially."""
        self._log("  cmake configure…\n")
        r1 = subprocess.run([cmake_exe, '-G', generator, str(src_dir)],
                            cwd=str(build_dir),
                            capture_output=True, text=True, timeout=120)
        if r1.returncode != 0:
            self._log("❌ cmake 配置失败 (exit %d)\n  %s\n" % (r1.returncode, r1.stderr[:500]))
            self._worker_done(r1.returncode)
            return

        self._log("  cmake build…\n")
        r2 = subprocess.run([cmake_exe, '--build', '.', '--config', 'Release',
                              '--target', 'package'],
                            cwd=str(build_dir),
                            capture_output=True, text=True, timeout=300)
        if r2.returncode != 0:
            self._log("❌ cmake 构建失败 (exit %d)\n  %s\n" % (r2.returncode, r2.stderr[:500]))
        else:
            out_dir = src_dir / 'bin' / 'Release'
            if (out_dir / 'win_flex.exe').exists():
                self._log("✅ winflexbison 构建成功: %s\n" % out_dir)
            else:
                self._log("⚠️ 构建完成但未找到 win_flex.exe\n")
        self._worker_done(r2.returncode)


# ══════════════════════════════════════════════════════════
#  Entry
# ══════════════════════════════════════════════════════════

def main():
    QApplication.setStyle('Fusion')
    app = QApplication(sys.argv)
    app.setApplicationName('FBX Bindings Config')

    palette = QPalette()
    for role, color in [
        (QPalette.Window,          QColor(45, 45, 48)),
        (QPalette.WindowText,      QColor(212, 212, 212)),
        (QPalette.Base,            QColor(30, 30, 30)),
        (QPalette.AlternateBase,   QColor(45, 45, 48)),
        (QPalette.ToolTipBase,     QColor(30, 30, 30)),
        (QPalette.ToolTipText,     QColor(212, 212, 212)),
        (QPalette.Text,            QColor(212, 212, 212)),
        (QPalette.Button,          QColor(60, 60, 64)),
        (QPalette.ButtonText,      QColor(212, 212, 212)),
        (QPalette.BrightText,      Qt.red),
        (QPalette.Highlight,       QColor(14, 99, 156)),
        (QPalette.HighlightedText, Qt.white),
    ]:
        palette.setColor(role, color)
    app.setPalette(palette)

    win = FbxConfigWindow()
    win.show()
    sys.exit(app.exec())


if __name__ == '__main__':
    main()
