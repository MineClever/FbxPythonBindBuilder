#coding=utf-8
import os, sys, shutil, re, time
import platform
import multiprocessing
import subprocess
import FbxUtils

WINDOWS_PLATFORM = (platform.system() == 'Windows' or platform.system() == "Microsoft")

# Python module extension
SIP_MODULE_EXT     = '.pyd' if WINDOWS_PLATFORM else '.so'
SIP_MODULE_NAME    = 'fbxsip'
SIP_PRIVATE_MODULE = []

EXTRA_INCLUDE_DIRS     = []
EXTRA_INCLUDE_DIRS_MAC = []
EXTRA_LIBS_DIR         = []
EXTRA_STATIC_LIBS      = []
EXTRA_LIBS             = []
SIZE_T_AS_ULONG        = None

# ---- Visual Studio auto-detection ----
# Maps VS year -> (vsCompiler folder name, vcCompiler prefix, vcvars env var)
VS_YEAR_MAP = {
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
    """Detect the latest Visual Studio installation.
    Returns (vsCompiler, vcCompiler, vsYear) or raises RuntimeError."""
    # 1) vswhere.exe (VS 2017+)
    vswhere_candidates = [
        r'C:\Program Files (x86)\Microsoft Visual Studio\Installer\vswhere.exe',
        r'C:\Program Files\Microsoft Visual Studio\Installer\vswhere.exe',
    ]
    for vspath in vswhere_candidates:
        if os.path.exists(vspath):
            try:
                result = subprocess.run(
                    [vspath, '-latest', '-format', 'json', '-products', '*'],
                    capture_output=True, text=True, timeout=15)
                if result.returncode == 0:
                    import json
                    data = json.loads(result.stdout)
                    if data:
                        ver_str = data[0].get('installationVersion', '')
                        major_ver = ver_str.split('.')[0] if ver_str else ''
                        # major_ver 17 -> 2022, 16 -> 2019, 15 -> 2017
                        vs_year_map_rev = {'17': '2022', '16': '2019', '15': '2017'}
                        if major_ver in vs_year_map_rev:
                            year = vs_year_map_rev[major_ver]
                        elif major_ver.isdigit():
                            year = str(2010 + int(major_ver))
                        else:
                            year = '2022'
                        if year in VS_YEAR_MAP:
                            vs, vc, _ = VS_YEAR_MAP[year]
                            return vs, vc, year
            except Exception:
                pass

    # 2) Environment variables
    for year in sorted(VS_YEAR_MAP.keys(), reverse=True):
        vs, vc, env_var = VS_YEAR_MAP[year]
        if os.getenv(env_var):
            return vs, vc, year

    # 3) Registry (SxS)
    if WINDOWS_PLATFORM:
        try:
            import winreg
            key = winreg.OpenKey(winreg.HKEY_LOCAL_MACHINE,
                                 r'SOFTWARE\Microsoft\VisualStudio\SxS\VS7')
            i = 0
            while True:
                try:
                    ver, path, t = winreg.EnumValue(key, i)
                    major = ver.split('.')[0]
                    vm = {'17': '2022', '16': '2019', '15': '2017', '14': '2015'}
                    year = vm.get(major)
                    if year and year in VS_YEAR_MAP and os.path.isdir(path):
                        vs, vc, _ = VS_YEAR_MAP[year]
                        return vs, vc, year
                    i += 1
                except WindowsError:
                    break
        except Exception:
            pass

    raise RuntimeError("Cannot detect Visual Studio. Make sure VS 2017+ is installed.")

# Auto-detect VS
try:
    vsCompiler, vcCompiler, _ = detect_vs()
except RuntimeError as e:
    print("WARNING: " + str(e))
    print("         Fallback to vs2019/vc140.")
    vsCompiler = "vs2019"
    vcCompiler = "vc140"

vsPlatform = "win32-msvc%s" % (vsCompiler.replace('vs', ''))

# default supported python modules.
# The script is decomposing the module to figure out what it needs to build. If more (or different modules) are
# desired, make sure to change gModules, gPlatformTag and gUCSCompatible.
gModules   = ["Python2_x86","Python2_ucs4_x86",
              "Python2_x64","Python2_ucs4_x64",
              "Python3_x86","Python3_x64",
              "Python2_ub", "Python3_ub"]
gPlatformTag = {
    'Python2_x86'     :'FBX_X86',
    'Python2_ucs4_x86':'FBX_X86',
    'Python2_x64'     :'FBX_X64',
    'Python2_ucs4_x64':'FBX_X64',
    'Python3_x86'     :'FBX_X86',
    'Python3_x64'     :'FBX_X64',
    'Python2_ub'      :'FBX_X86_X64',
    'Python3_ub'      :'FBX_X86_X64'
}
gUCScompatible = {
    'Python2_x86'     : 65535,
    'Python2_ucs4_x86': 1114111,
    'Python2_x64'     : 65535, 
    'Python2_ucs4_x64': 1114111,
    'Python3_x86'     : 1114111,
    'Python3_x64'     : 1114111,
    'Python2_ub'      : 65535,
    'Python3_ub'      : 1114111
}

rootPath        = os.path.dirname(os.path.abspath(sys.argv[0]))
buildPath       = os.path.join(rootPath, 'build')
distribPath     = os.path.join(buildPath, 'Distrib', 'site-packages')
inclDstFolder   = False
libBaseDir      = os.path.join(buildPath, 'fbx')
docBaseDir      = os.path.join(libBaseDir, 'doc')
cmdLineDescr    = "PythonBindings.py module module [buildsip]"

def PrintError(txt):
    print ("\n================================================================================================\n")
    FbxUtils.Log(2, "ERROR: " + txt)
    print ("\n================================================================================================\n")
    exit(1)

    
def log(txt):
    msg = "=> " + txt + "\n"
    FbxUtils.Log(1, msg)


def test_python_fbx_examples(fbx_wrapper_dir, build_dir, sdk_lib_dir):
    log("")
    log("-=[ Testing the samples ]=-")
    log("")

    shutil.copyfile(os.path.join(fbx_wrapper_dir, 'common/FbxCommon.py'), os.path.join(sdk_lib_dir, 'FbxCommon.py'))
    src_samples_dir = os.path.join(fbx_wrapper_dir, 'samples')
    dst_samples_dir = os.path.join(build_dir, 'samples')
    try:
        FbxUtils.DirCopy(src_samples_dir, dst_samples_dir)
    except:
        PrintError("Failed to copy samples directories")
        exit(1)
    
    example_dirs = (
        os.path.join(dst_samples_dir, 'Audio'),
        os.path.join(dst_samples_dir, 'ExportScene01'),
        os.path.join(dst_samples_dir, 'ExportScene02'),
        os.path.join(dst_samples_dir, 'ExportScene03'),
        os.path.join(dst_samples_dir, 'ExportScene04'),
        os.path.join(dst_samples_dir, 'Layers'),
        os.path.join(dst_samples_dir, 'SplitMeshPerMaterial'),
    )
    example_scripts = (
        'Audio.py',
        'ExportScene01.py', 
        'ExportScene02.py', 
        'ExportScene03.py',
        'ExportScene04.py', 
        'Layers.py', 
        'SplitMeshPerMaterial.py multiplematerials.FBX',        
    )

    os.environ['PYTHONPATH'] = sdk_lib_dir
    for index in range(len(example_dirs)):
        os.chdir(example_dirs[index])
        command = " ".join(['"' + sys.executable + '"', example_scripts[index]])
        log("  RUN COMMAND       : %s" % command)
        result = os.system(command)
    
    os.chdir(os.path.join(dst_samples_dir, 'ImportScene'))
    files = (
        '../Audio/Audio.fbx',
        '../ExportScene01/ExportScene01.fbx',
        '../ExportScene02/ExportScene02.fbx',
        '../ExportScene03/ExportScene03.fbx',
        '../ExportScene04/ExportScene04.fbx',
        '../Layers/Layers.fbx'
    )

    dump_output = '' if WINDOWS_PLATFORM else '> /dev/null'
    for index in range(len(files)):
        command = " ".join(['"' + sys.executable + '"', 'ImportScene.py', files[index], dump_output])
        log("  RUN COMMAND       : %s" % command)
        result = os.system(command)


def generate_python_fbx_documentation(python_dir, api_doc_dir):
    if WINDOWS_PLATFORM:
        # documentation can only be generated on Windows
        log("")
        log("-=[ Generating documentation ]=-")
        log("")

        pydocInstallPath = os.path.dirname(sys.executable) + "/Lib"

        os.chdir(python_dir)
        log("%s" % pydocInstallPath)
        command = sys.executable + " " + pydocInstallPath + "/pydoc.py -w fbx"
        log("%s" % command)
        os.system(command)

        if not os.path.exists(api_doc_dir):
            os.mkdir(api_doc_dir)

        # The generation with pydoc can take a while so wait until file exists before copying
        timeout = 0
        while ((not os.path.exists(os.path.join(python_dir, "fbx.html"))) and (timeout < 60)):
            time.sleep(1)
            timeout += 1

        shutil.copyfile(os.path.join(python_dir, "fbx.html"), os.path.join(api_doc_dir, "fbx.html"))


def ResetDirectory(build_dir):
    timeout = 100
    while timeout:
        try:
            FbxUtils.DirDelete(build_dir)
            timeout = 0
        except:
            timeout -= 1
            time.sleep(0.01)
    try:

        FbxUtils.DirCreate(build_dir)
    except:
        PrintError("Cannot reset build directory: %s" % build_dir)


def Clean(python_dir):
    # Clear the generated sip files by last build
    if os.path.exists(os.path.join(python_dir, SIP_MODULE_NAME + SIP_MODULE_EXT)):
        os.remove(os.path.join(python_dir, SIP_MODULE_NAME + SIP_MODULE_EXT))

    if os.path.exists(os.path.join(python_dir, 'sipconfig.py')):
        os.remove(os.path.join(python_dir, 'sipconfig.py'))
    if os.path.exists(os.path.join(python_dir, 'sipdistutils.py')):
        os.remove(os.path.join(python_dir, 'sipdistutils.py'))

    sipconfig = os.path.join(python_dir, 'sipconfig.pyc')
    if os.path.exists(sipconfig):
        os.remove(sipconfig)

    # with python3.2+ the sipconfig compiled file goes inside the __pycache__
    sipconfig = os.path.join(python_dir,"__pycache__")
    if os.path.exists(sipconfig):
        shutil.rmtree(sipconfig)

    # Residual files 
    if WINDOWS_PLATFORM:
        if os.path.exists(os.path.join(python_dir, 'sip.exe')):
            os.remove(os.path.join(python_dir, 'sip.exe'))
        if os.path.exists(os.path.join(python_dir, 'sip.h')):
            os.remove(os.path.join(python_dir, 'sip.h'))
        if os.path.exists(os.path.join(python_dir, 'fbx.html')):
            os.remove(os.path.join(python_dir, 'fbx.html'))


def vcvars(platform_tag):
    """Locate vcvars64.bat via vswhere -find, then fall back to env vars."""
    tag_suffix = '64' if platform_tag == 'FBX_X64' else '32'
    vcvars_name = 'vcvars' + tag_suffix + '.bat'

    # 1) vswhere -find (most reliable, VS 2017+)
    for root in [
        r'C:\Program Files (x86)\Microsoft Visual Studio\Installer\vswhere.exe',
        r'C:\Program Files\Microsoft Visual Studio\Installer\vswhere.exe',
    ]:
        if os.path.exists(root):
            try:
                # Use forward slashes to avoid \b being interpreted as backspace
                result = subprocess.run(
                    [root, '-latest', '-find', 'VC/Auxiliary/Build/' + vcvars_name,
                     '-products', '*'],
                    capture_output=True, text=True, timeout=15)
                if result.returncode == 0:
                    lines = [l.strip() for l in result.stdout.strip().splitlines() if l.strip()]
                    for line in lines:
                        if os.path.isfile(line):
                            log("  VS vcvars: %s" % line)
                            return line
            except Exception:
                pass

    # 2) vswhere JSON: enumerate ALL installations, prefer non-BuildTools
    for root in [
        r'C:\Program Files (x86)\Microsoft Visual Studio\Installer\vswhere.exe',
        r'C:\Program Files\Microsoft Visual Studio\Installer\vswhere.exe',
    ]:
        if os.path.exists(root):
            try:
                result = subprocess.run(
                    [root, '-format', 'json', '-products', '*'],
                    capture_output=True, text=True, timeout=15)
                if result.returncode == 0:
                    import json
                    data = json.loads(result.stdout)
                    # Sort: non-BuildTools first, then BuildTools
                    data.sort(key=lambda x:
                        1 if 'BuildTools' in x.get('catalog', {}).get('productDisplayName', '') else 0)
                    for inst in data:
                        inst_path = inst.get('installationPath', '')
                        if inst_path:
                            for cand in [
                                os.path.join(inst_path, 'VC', 'Auxiliary', 'Build', vcvars_name),
                            ]:
                                cand = os.path.normpath(cand)
                                if os.path.isfile(cand):
                                    log("  VS vcvars: %s" % cand)
                                    return cand
            except Exception:
                pass

    # 3) Env var search
    for var in ['VS170COMNTOOLS', 'VS160COMNTOOLS', 'VS150COMNTOOLS', 'VS140COMNTOOLS']:
        d = os.environ.get(var, '')
        if d:
            for cand in [
                os.path.join(d, '..', '..', 'VC', 'Auxiliary', 'Build', vcvars_name),
            ]:
                cand = os.path.normpath(cand)
                if os.path.isfile(cand):
                    log("  VS vcvars: %s" % cand)
                    return cand

    log("WARNING: Cannot locate %s - nmake may not be available" % vcvars_name)
    return ''


def osarch(platform_tag):
    result = ''
    if platform.system() == 'Darwin':
        if platform_tag == 'FBX_X86_X64':
            result = ' --arch=i386 --arch=x86_64'
        elif platform_tag == 'FBX_X64':
            result = ' --arch=x86_64'
        elif platform_tag == 'FBX_X86':
            result = ' --arch=i386'
    return result


def tag(platform_tag):
    if platform_tag == 'FBX_X64':
        t = '-t FBX_X64 '
    elif platform_tag == 'FBX_X86':
        t = '-t FBX_X86 '
    else:
        t = '-t FBX_X64 '

    if SIZE_T_AS_ULONG:
        # disable SIZE_T_AS_ULONGLONG feature so we define_sip_module
        # size_t as 'unsigned long' instead of 'unsigned long long'
        t = t + ' -x SIZE_T_AS_ULONGLONG'

    return t


def FindSipconfig():
    # look into the registered sites for sipconfig.py
    import site
    sites = site.getsitepackages()
    sites.append(site.getusersitepackages())

    for s in sites:
        sipconfigpy = os.path.join(s, 'sipconfig.py')
        try:
            if FbxUtils.FileExist(sipconfigpy):
                return s
        except:
            pass
    return ''


def GetSipVersionFromFile(file):
    f = open(file, 'r')
    content = f.read()
    f.close();

    version = [0, 0, 0]
    v = re.search('sip_version_str = "[0-9]+.[0-9]+.[0-9]+"', content)
    if v:
        tmp = v.group().replace('sip_version_str = ', '').replace('"', "")
        tmp = tmp.split('.')
        if len(tmp):
            version = []
            version.append(int(tmp[0]))
            version.append(int(tmp[1]) if len(tmp) >= 2 else 0)
            version.append(int(tmp[2]) if len(tmp) >= 3 else 0)

    return version

def GetSipVersionFromConfig(sipconfig):
    sip_version_str = sipconfig._pkg_config.get('sip_version_str')
    sipVer = sip_version_str.split('.')

    version = [0, 0, 0]
    if len(sipVer):
        version = []
        version.append(int(sipVer[0]))
        version.append(int(sipVer[1]) if len(sipVer) >= 2 else 0)
        version.append(int(sipVer[2]) if len(sipVer) >= 3 else 0)

    return version


def _winflexbison_dir():
    """Locate the winflexbison binary directory.
    Returns (path_to_bin_dir, True if freshly built) or (None, False)."""
    candidates = []
    script_dir = os.path.dirname(os.path.abspath(sys.argv[0]))
    for base in [script_dir, os.path.join(script_dir, 'ext')]:
        for variant in [('bin', 'Release'), ('build', 'Debug')]:
            p = os.path.normpath(os.path.join(base, 'winflexbison', variant[0], variant[1]))
            if p not in candidates:
                candidates.append(p)
    for c in candidates:
        if os.path.isdir(c) and os.path.isfile(os.path.join(c, 'win_flex.exe')):
            return c, False
    return None, False


def _build_winflexbison():
    """Build winflexbison from source using CMake + MSVC if binaries missing."""
    script_dir = os.path.dirname(os.path.abspath(sys.argv[0]))
    wfb_src = os.path.join(script_dir, 'ext', 'winflexbison')
    if not os.path.isfile(os.path.join(wfb_src, 'CMakeLists.txt')):
        return False

    # Check output dir
    out_dir = os.path.join(wfb_src, 'bin', 'Release')
    if os.path.isfile(os.path.join(out_dir, 'win_flex.exe')):
        return True  # Already built

    log("  Building winflexbison from source...")

    # Locate VS generator (detect_vs returns (vsCompiler, vcCompiler, year_string))
    _, _, vs_year = detect_vs()
    gen_map = {'2022': 'Visual Studio 17 2022', '2019': 'Visual Studio 16 2019',
               '2017': 'Visual Studio 15 2017'}
    generator = gen_map.get(vs_year, 'Visual Studio 17 2022')

    build_dir = os.path.join(wfb_src, 'CMakeBuild')
    if not os.path.isdir(build_dir):
        os.makedirs(build_dir)

    # Find cmake
    cmake_exe = None
    for candidate in [r'C:\Program Files\CMake\bin\cmake.exe',
                      r'C:\Program Files (x86)\CMake\bin\cmake.exe']:
        if os.path.isfile(candidate):
            cmake_exe = candidate
            break
    if not cmake_exe:
        cmake_exe = 'cmake'

    try:
        log("  cmake -G \"%s\" .." % generator)
        r1 = subprocess.call([cmake_exe, '-G', generator, wfb_src], cwd=build_dir,
                              stdout=subprocess.DEVNULL, stderr=subprocess.DEVNULL)
        if r1 != 0:
            log("  WARNING: cmake configuration failed (exit %d)" % r1)
            return False

        log("  cmake --build . --config Release --target package")
        r2 = subprocess.call([cmake_exe, '--build', '.', '--config', 'Release',
                               '--target', 'package'],
                              cwd=build_dir,
                              stdout=subprocess.DEVNULL, stderr=subprocess.DEVNULL)
        if r2 != 0:
            log("  WARNING: cmake build failed (exit %d)" % r2)
            return False

        log("  winflexbison built: %s" % out_dir)
        return os.path.isfile(os.path.join(out_dir, 'win_flex.exe'))
    except Exception as e:
        log("  WARNING: cmake build exception: %s" % e)
        return False


def _prepare_sip_sources(sip_dir):
    """Ensure SIP source tree has generated files (configure.py, lexer.c, parser.c).
    Configuration file configure.py is required by the build system; if missing,
    it is generated via build.py prepare (requires flex/bison for lexer/parser).
    The intermediate siplib/sip.h.in is always generated from sip.h.in.in if needed,
    even when configure.py already exists."""
    configpy = os.path.join(sip_dir, 'configure.py')
    has_configure = os.path.exists(configpy)

    # Always generate siplib/sip.h.in from sip.h.in.in if missing.
    # configure.py itself needs siplib/sip.h.in to exist.
    sip_h_in_in = os.path.join(sip_dir, 'siplib', 'sip.h.in.in')
    sip_h_in = os.path.join(sip_dir, 'siplib', 'sip.h.in')
    if os.path.exists(sip_h_in_in) and not os.path.exists(sip_h_in):
        log("  Generating siplib/sip.h.in from sip.h.in.in...")
        try:
            with open(sip_h_in_in) as f:
                content = f.read()
            content = content.replace('@RM_HEXVERSION@', '041308')
            content = content.replace('@RM_RELEASE@', '4.19.8')
            with open(sip_h_in, 'w') as f:
                f.write(content)
        except Exception as e:
            log("  WARNING: failed to generate sip.h.in: %s" % e)

    if has_configure:
        return True  # Already prepared, sip.h.in was regenerated above

    prepare_script = os.path.join(sip_dir, 'build.py')
    if not os.path.exists(prepare_script):
        log("  WARNING: SIP sources not prepared (no configure.py or build.py)")
        return False

    # 2. Try to locate flex/bison (winflexbison submodule or TOOL_PATH)
    flex_ready = False
    if WINDOWS_PLATFORM:
        # Check if flex already available (e.g. via TOOL_PATH in batch script)
        for p in os.environ.get('PATH', '').split(os.pathsep):
            if os.path.isfile(os.path.join(p, 'flex.exe')) or os.path.isfile(os.path.join(p, 'flex')):
                flex_ready = True
                break
        if not flex_ready:
            wfb_dir, _ = _winflexbison_dir()
            if not wfb_dir:
                # Build from source if pre-built binaries not found
                if _build_winflexbison():
                    wfb_dir, _ = _winflexbison_dir()

            if wfb_dir:
                log("  winflexbison: %s" % wfb_dir)
                os.environ['PATH'] = wfb_dir + os.pathsep + os.environ.get('PATH', '')
                helper_dir = os.path.join(sip_dir, '.flex_bison_wrappers')
                if not os.path.isdir(helper_dir):
                    os.mkdir(helper_dir)
                for wrapper, target in [('flex.bat', 'win_flex.exe'), ('bison.bat', 'win_bison.exe')]:
                    wrapper_path = os.path.join(helper_dir, wrapper)
                    target_path = os.path.join(wfb_dir, target)
                    if not os.path.exists(wrapper_path) and os.path.exists(target_path):
                        with open(wrapper_path, 'w') as f:
                            f.write('@echo off\n"%s" %%*\n' % target_path)
                os.environ['PATH'] = helper_dir + os.pathsep + os.environ['PATH']
                flex_ready = True

        if not flex_ready:
            log("  WARNING: flex/bison not found in PATH or winflexbison; build.py prepare may fail")
    else:
        flex_ready = True

    # 3. Run build.py prepare
    log("RUN PREPARE      : %s" % prepare_script)
    ret = subprocess.call([sys.executable, prepare_script, 'prepare', '--quiet'],
                          cwd=sip_dir, shell=False)
    if ret != 0:
        log("WARNING: build.py prepare exit code %d" % ret)
        return os.path.exists(configpy)
    return True


def BuildSipModule(python_dir, build_dir, platform_tag, define_sip_module):
    # --------------------------------------
    # compile sip
    # --------------------------------------
    sip_dir = os.environ["SIP_ROOT"]
    log("SIP              : %s\n" % sip_dir)
    log("")
    log("-=[ Build SIP Module ]=-")
    log("")

    sip_module_name = ''
    if define_sip_module:
        sip_module_name = ' --sip-module='+SIP_MODULE_NAME

    # Clear the generated sip files by last build (if this script is launched manually residues may exist in the folder)
    Clean(python_dir)

    os.chdir(sip_dir)
    log("CURRENT DIR      : %s" % sip_dir)

    # ---- Prepare SIP source (generate configure.py, lexer.c, parser.c) ----
    _prepare_sip_sources(sip_dir)

    # ---- Run configure.py ----
    command = '"' + sys.executable + '"' + ' configure.py ' + sip_module_name + \
              ' -b ' + build_dir + ' -d ' + python_dir + \
              ' ' + osarch(platform_tag) + ' -e ' + build_dir

    log("RUN COMMAND      : %s" % command)
    os.system(command)

    if WINDOWS_PLATFORM:
        vc = vcvars(platform_tag)

        # Ensure configure.py's generated files exist before running nmake.
        # configure.py patches siplib/sip.h, siplib/siplib.c from .in templates
        # during its patch_files() step.  If these files are missing (e.g. after
        # git clean -fdX removed gitignored build artifacts), re-run patch_files
        # logic to regenerate them.
        missing = []
        for required in ['siplib', 'sip.h'], ['siplib', 'siplib.c'], ['siplib', 'siplib.sbf']:
            fn = os.path.join(sip_dir, required[0], required[1])
            if not os.path.isfile(fn):
                missing.append(fn)
        if missing:
            log("  Regenerating configure.py output files after clean...")
            # Re-run configure.py with minimal flags to regenerate patched files
            cmd2 = ('"' + sys.executable + '" configure.py'
                    ' -b "' + build_dir + '" -d "' + build_dir + '"'
                    ' -e "' + build_dir + '"')
            ret = os.system(cmd2)
            if ret != 0:
                log("  WARNING: configure.py regeneration failed")
            # Verify files appeared
            still_missing = [fn for fn in missing if not os.path.isfile(fn)]
            if still_missing:
                log("  WARNING: some generated files still missing: %s" % still_missing)

        bat_file = open('compile.bat', 'w')
        bat_file.write('@echo off\n')
        if vc and os.path.isfile(vc):
            bat_file.write('call "' + vc + '"\n')
        else:
            bat_file.write('REM vcvars not found, hoping nmake is in PATH\n')
        bat_file.write('set CL=/MP\n')
        # Build sipgen first, then siplib — each via its own Makefile directly
        # to avoid issues with the top-level Makefile's sub-make delegation.
        bat_file.write('cd sipgen\n')
        bat_file.write('nmake /nologo clean\n')
        bat_file.write('nmake /nologo\n')
        bat_file.write('nmake /nologo install\n')
        bat_file.write('cd ..\n')
        bat_file.write('cd siplib\n')
        bat_file.write('nmake /nologo clean\n')
        bat_file.write('nmake /nologo\n')
        bat_file.write('nmake /nologo install\n')
        bat_file.write('cd ..\n')
        bat_file.write('REM Copy sipconfig.py and sipdistutils.py to build dir\n')
        bat_file.write('copy /y sipconfig.py "' + build_dir + '"\\sipconfig.py\n')
        bat_file.write('copy /y "' + sip_dir + '"\\sipdistutils.py "' + build_dir + '"\\sipdistutils.py\n')
        bat_file.close()
        compile_bat = os.path.join(os.getcwd(), 'compile.bat')
        log("COMPILE.BAT      : %s" % compile_bat)
        subprocess.call(compile_bat, shell=True)
    else:
        log("RUN COMMAND    : %s" % 'make clean')
        subprocess.call('make clean', shell=True)
        log("RUN COMMAND    : %s" % 'make')
        subprocess.call('make', shell=True)
        log("RUN COMMAND    : %s" % 'make install')
        subprocess.call('make install', shell=True)

    os.chdir(python_dir)
    log("CURRENT DIR      : %s" % python_dir)


def main(args):

    # Display help if wrong number arguments
    nbArgs = len(args)
    if nbArgs < 2 or nbArgs > 5:
        mods = " | ".join(gModules)
        print ("Syntax: " + cmdLineDescr + " [test] [doc]\n")
        print ("        modules = " + mods)
        exit(1)

    # get and validate arguments
    moduleFound = False
    inputModule = args[1]
    for module in gModules:
        if inputModule.lower() == module.lower():
            inputModule = module
            moduleFound = True
            break

    if not moduleFound:
        PrintError("No module name match for: "+ inputModule)

    # Asking this scrip to build Sip, will requires the sources of Riverbanks Sip code version 4.19.3
    # more recent versions have not been tested. Important: this step generates an fbxsip.pyd module to
    # avoid any conflicts with other existing sip modules. For code more recent than 4.19.3, you must be sure that
    # an fbxsip.pyd module is created (at the time this comment has been written, the latest Sip sources are
    # version 4.19.13 but it looks like these sources hardcode the target to sip.py instead of using the --sip-module
    # name defined in the configuration.
    buildSip = False
    test = False
    doc = False

    for i in range(2,nbArgs):
        if args[i].lower() == 'buildsip': buildSip = True;
        if args[i].lower() == 'test': test = True;
        if args[i].lower() == 'doc': doc = True;
        
    # make sure the python interpreter running this script is the correct version with
    # the specified module
    pyVer = sys.version.split(' ')[0].replace('.','')[:2]
    v = inputModule.replace('Python', '')[:2]
    if v[0] != pyVer[0]:
        PrintError("The interpreter running this script mismatch the requested target version: " + inputModule)

    # make sure the python interpreter running this script is UCS compatible with the
    # specified module
    if not (gUCScompatible[inputModule] == sys.maxunicode):        
        PrintError("The interpreter running this script is not UCS compliant with target: " + inputModule)

    # setup build environment    
    fbx_wrapper_dir   = rootPath

    dst_folder        = re.sub(r'Python[0-9]+_', 'Python'+pyVer+'_', inputModule)
    build_dir         = os.path.join(buildPath, dst_folder)
    python_dir        = os.path.dirname(os.path.abspath(sys.argv[0]))

    sip_subfolder     = 'sip'
    sbf_filename      = 'fbx_module.sbf'

    # FBX_X64 or FBX_X86
    platform_tag      = gPlatformTag[inputModule]
    os.environ["ENV_PLATEFORM_TAG"] = platform_tag # python2.7 is more strict. tools/sip/config.py needs it!
    os.environ["ENV_DISTRIB_DIR"] = distribPath

    # Set the extra folders
    if not "FBXSDK_ROOT" in os.environ:
        PrintError("Missing definition of environment variable FBXSDK_ROOT")
        
    fbxsdkRootPath = os.path.normpath(os.environ["FBXSDK_ROOT"])
    platform_tag = os.environ["ENV_PLATEFORM_TAG"]

    global EXTRA_INCLUDE_DIRS
    global EXTRA_INCLUDE_DIRS_MAC
    global EXTRA_LIBS_DIR
    global EXTRA_STATIC_LIBS
    global EXTRA_LIBS
    global SIZE_T_AS_ULONG
    
    if WINDOWS_PLATFORM:
        if platform_tag == "FBX_X86":
            libPath = os.path.join(fbxsdkRootPath, 'lib', vsCompiler, 'x86', 'Release')
            if 'FBXSDK_LIBS_32_FOLDER' in os.environ:
                libPath = os.environ['FBXSDK_LIBS_32_FOLDER']
        elif platform_tag == "FBX_X64":
            libPath = os.path.join(fbxsdkRootPath, 'lib', vsCompiler, 'x64', 'Release')
            if 'FBXSDK_LIBS_64_FOLDER' in os.environ:
                libPath = os.environ['FBXSDK_LIBS_64_FOLDER']

        # Fallback if the exact vsCompiler directory doesn't exist in the FBX SDK:
        # scan for the latest available VS lib directory instead.
        if not os.path.isdir(libPath):
            lib_dir = os.path.join(fbxsdkRootPath, 'lib')
            if os.path.isdir(lib_dir):
                # 1) Try flat 'x64/release/' layout (FBX SDK 2020.3.x+, no VS subfolder)
                flat_dirs = {
                    'FBX_X64': ('x64', 'release'),
                    'FBX_X86': ('x86', 'release'),
                }
                flat_sub, flat_build = flat_dirs.get(platform_tag, ('x64', 'release'))
                flat_path = os.path.join(lib_dir, flat_sub, flat_build)
                if os.path.isdir(flat_path):
                    warn = "WARNING: FBX SDK lib path '%s' not found.\n" % libPath
                    warn += "         Falling back to flat layout '%s'." % flat_path
                    log(warn)
                    libPath = flat_path
                else:
                    # 2) Scan for highest available VS version directory (older FBX SDK)
                    available = sorted(
                        [d for d in os.listdir(lib_dir) if re.match(r'^vs\d{4}$', d)],
                        reverse=True
                    )
                    if available:
                        fallback_vs = available[0]
                        warn = "WARNING: FBX SDK lib path '%s' not found.\n" % libPath
                        warn += "         Falling back to '%s' (highest available in FBX SDK)." % fallback_vs
                        log(warn)
                    if platform_tag == "FBX_X86":
                        libPath = os.path.join(fbxsdkRootPath, 'lib', fallback_vs, 'x86', 'Release')
                    else:
                        libPath = os.path.join(fbxsdkRootPath, 'lib', fallback_vs, 'x64', 'Release')

        EXTRA_LIBS_DIR = [libPath]
        EXTRA_LIBS = ["libfbxsdk-md", "zlib-md", "libxml2-md", "Advapi32", "Wininet"]

    elif platform.system()=="Linux":
        if platform_tag == "FBX_X86":
            libPath = os.path.join(fbxsdkRootPath, 'lib', 'gcc', 'x86', 'release')
            if 'FBXSDK_LIBS_32_FOLDER' in os.environ:
                libPath = os.environ['FBXSDK_LIBS_32_FOLDER']
        elif platform_tag == "FBX_X64":
            libPath = os.path.join(fbxsdkRootPath, 'lib', 'gcc', 'x64', 'release')
            if 'FBXSDK_LIBS_64_FOLDER' in os.environ:
                libPath = os.environ['FBXSDK_LIBS_64_FOLDER']

        EXTRA_LIBS_DIR = [libPath]
        EXTRA_LIBS = ["z", "xml2"]
        EXTRA_STATIC_LIBS = [os.path.join(libPath, "libfbxsdk.a")]
                
    elif platform.system()=="Darwin":
        libPath = os.path.join(fbxsdkRootPath, 'lib', 'clang', 'release')
        if 'FBXSDK_LIBS_64_FOLDER' in os.environ:
            libPath = os.environ['FBXSDK_LIBS_64_FOLDER']
            
        EXTRA_LIBS_DIR = [libPath]
        EXTRA_LIBS = ["z", "xml2", "iconv"]
        EXTRA_STATIC_LIBS = ['"' + os.path.join(libPath, "libfbxsdk.a") + '"']

    # Extra required folders
    EXTRA_INCLUDE_DIRS = [os.path.join(fbxsdkRootPath,"include")]
    EXTRA_INCLUDE_DIRS_MAC = [os.path.join(fbxsdkRootPath,"include"),
                              "/usr/include",
                              "/usr/lib/gcc/i686-apple-darwin10/4.0.1/include",
                              "/usr/include/c++/4.0.0"]


    log("SRC PYTHON       : %s" % fbx_wrapper_dir)
    log("SCRIPT PATH      : %s" % python_dir)
    log("BUILD PATH       : %s" % build_dir)      
    log("SDK Headers      : %s" % EXTRA_INCLUDE_DIRS)
    log("Machine Type     : %s" % platform.machine())
    log("LIB PATH         : %s" % EXTRA_LIBS_DIR)
    log("PLATFORM TAG     : %s" % platform_tag)

    # make sure 'build_dir' exists and is empty
    ResetDirectory(build_dir)

    sipRootPath = FindSipconfig()
    if buildSip:
        # Check if we have the Riverbanks Sip sources properly installed. This is mandatory.
        # We assume that we have a valid installation if the folder exists and contains the
        # file 'configure.py'
        if not "SIP_ROOT" in os.environ:
            PrintError("Missing definition of environment variable SIP_ROOT")

        sipRootPath = os.path.normpath(os.environ["SIP_ROOT"])
        if not os.path.exists(sipRootPath):
            PrintError("SIP_ROOT directory not found: %s" % sipRootPath)
        configpy = os.path.join(sipRootPath, 'configure.py')
        if not FbxUtils.FileExist(configpy):
            # Auto-generate configure.py (and lexer.c/parser.c) via build.py prepare
            log("SIP configure.py not found - running build.py prepare...")
            if not _prepare_sip_sources(sipRootPath):
                PrintError("build.py prepare failed - cannot generate configure.py in %s" % sipRootPath)
            if not FbxUtils.FileExist(configpy):
                PrintError("build.py prepare completed but configure.py still missing in %s" % sipRootPath)
            log("build.py prepare completed successfully")

        sip_ver = GetSipVersionFromFile(configpy)
        sip_module_define = True
        if sip_ver[0] >= 4 and sip_ver[1] >= 19 and sip_ver[2] >= 9:
            sip_module_define = False

        if int(pyVer[0]) < 3 or (int(pyVer[0]) == 3 and int(pyVer[1]) < 5):
            SIZE_T_AS_ULONG = True
        
        # Force building the sip module with our local version.
        # pre-installed sip may not play nice
        BuildSipModule(build_dir, build_dir, platform_tag, sip_module_define)
        sipRootPath = build_dir
        sys.path.insert(0, build_dir)

    try:
        sipconfigpy = os.path.join(sipRootPath, 'sipconfig.py')
        if not os.path.exists(sipRootPath) or not FbxUtils.FileExist(sipconfigpy):
            PrintError("Unable to automatically locate sipconfig.py. Make sure Sip is installed in one of the\n" +
                       "       standard sites before running the script. Or install sources from RiverBank site\n" +
                       "       and use the 'buildsip' option.")

        log("Sipconfig Path   : %s" % sipRootPath)
        sys.path.append(sipRootPath)
        import sipconfig
    except ImportError:
        PrintError("Unable to import sipconfig module.")

    # get Sip version
    global SIP_PRIVATE_MODULE
    global SIP_MODULE_NAME
    
    sip_ver = GetSipVersionFromConfig(sipconfig)
    if buildSip:
        if sip_module_define:
            if sip_ver[2] >= 9: SIP_PRIVATE_MODULE = ['-n', SIP_MODULE_NAME+SIP_MODULE_EXT]
            if sip_ver[0] >= 4 and sip_ver[1] >= 19 and sip_ver[2] > 3:
                sip_version_str = '.'.join(map(str,sip_ver))
                # we are building sip locally but the version we are using cannot generate fbxsip.x
                log("")
                log("WARNING: Using Sip version %s may not be able to compile '%s'" %
                    (sip_version_str, SIP_MODULE_NAME+SIP_MODULE_EXT))
        else:
            SIP_MODULE_NAME = 'sip'

    # --------------------------------------
    # compile fbx python binding
    # --------------------------------------
    log("\n")
    log("-=[ Build FBX Module ]=-")
    log("")
    config = sipconfig.Configuration()
    build_macros = config.build_macros()

    build_macros['CXXFLAGS_WARN_ON'] = ''
    if platform.system() == 'Linux':
        config.platform = 'linux-g++'
        build_macros['CXXFLAGS'] += ' -std=c++11 -Wno-unused-variable -Wno-sign-compare -Wno-strict-aliasing' 
    elif WINDOWS_PLATFORM:
        build_macros['CXXFLAGS'] += ' /EHsc'
        config.platform = vsPlatform
    elif platform.system() == 'Darwin':
        config.platform = 'macx-univ-g++'
        build_macros['CXXFLAGS'] += ' -std=c++11'

    config.set_build_macros(build_macros)
    
    """
    http://www.riverbankcomputing.co.uk/static/Docs/sip4/command_line.html
    -t <TAG>
        The SIP version tag (declared using a %Timeline directive) or the SIP platform tag (declared using the 
        %Platforms directive) to generate code for. This option may be given any number of times so long as the tags
        do not conflict.
    -c <DIR>
        The name of the directory (which must exist) into which all of the generated C or C++ code is placed. 
        By default no code is generated.
    -b <FILE>
        The name of the build file to generate. This file contains the information about the module needed by the 
        SIP build system to generate a platform and compiler specific Makefile for the module. By default the file
        is not generated.
    -I <DIR>
        The directory is added to the list of directories searched when looking for a specification file given in 
        an %Include or %Import directive. This option may be given any number of times.
    """
    sbf_fn = os.path.join(build_dir, sbf_filename)
    includes = os.path.join(fbx_wrapper_dir, sip_subfolder)
    module_sip = os.path.join(fbx_wrapper_dir, sip_subfolder, "fbx_module.sip")
    if len(SIP_PRIVATE_MODULE):
        command = " ".join(['"' + config.sip_bin + '"',
                            SIP_PRIVATE_MODULE[0], SIP_PRIVATE_MODULE[1],
                            "-o", tag(platform_tag), "-c", build_dir, "-b", sbf_fn,
                            "-y", os.path.join(build_dir, "fbx.pyi"),
                            "-I", includes, module_sip])
    else:
        command = " ".join(['"' + config.sip_bin + '"',
                        "-o", tag(platform_tag), "-c", build_dir, "-b", sbf_fn,
                        "-y", os.path.join(build_dir, "fbx.pyi"),
                        "-I", includes,
                       module_sip])
    log("  RUN COMMAND       : %s" % command)
    result = os.system(command)

    if result == 1:
        sys.exit(1)
    if platform.system() == 'Darwin':
        config.qt_framework = None  # Hack to avoid sip bug under Mac
    makefile = sipconfig.SIPModuleMakefile(config, sbf_filename, dir = build_dir)
    if platform.system() == 'Darwin':
        xtraflags = ['-framework', 'Carbon']
        if platform_tag == 'FBX_X86':
            xtraflags += ['-arch i386']
        elif platform_tag == 'FBX_X64':
            xtraflags += ['-arch x86_64']
        elif platform_tag == 'FBX_X86_X64':
            xtraflags += ['-arch i386', '-arch x86_64']
        makefile.extra_include_dirs = EXTRA_INCLUDE_DIRS_MAC
        makefile.extra_lflags = xtraflags
    else:
        makefile.extra_include_dirs = EXTRA_INCLUDE_DIRS

    if(platform.system() == 'Linux' and platform_tag == 'FBX_X86'):
        makefile.extra_cflags = ['-m32']
        makefile.extra_cxxflags = ['-m32']
        makefile.extra_lflags = ['-m32']

    makefile.extra_lib_dirs = EXTRA_LIBS_DIR
    makefile.extra_libs = EXTRA_LIBS  
    if len(EXTRA_STATIC_LIBS):
        makefile.LIBS.set(EXTRA_STATIC_LIBS)
    makefile.generate()    

    # build with MAKEFILE
    os.chdir(build_dir)
    log("CURRENT DIR         : %s" % build_dir)
    
    if WINDOWS_PLATFORM:
        vc = vcvars(platform_tag)
        compile_bat = os.path.join(os.getcwd(), 'compile.bat')
        bat_file = open(compile_bat, 'w')
        bat_file.write('@echo off\n')
        if vc and os.path.isfile(vc):
            bat_file.write('call "' + vc + '"\n')
        else:
            bat_file.write('REM vcvars not found, hoping nmake is in PATH\n')
        bat_file.write('set CL=/MP\n')
        bat_file.write('nmake\n')
        bat_file.close()
        subprocess.call(compile_bat, shell=True)
    else:
        os.system('make -j '+str(multiprocessing.cpu_count()))

    sdk_lib_dir = os.path.join(os.environ["ENV_DISTRIB_DIR"],libBaseDir)
    if inclDstFolder:
        sdk_lib_dir = os.path.join(os.environ["ENV_DISTRIB_DIR"],libBaseDir, dst_folder)
        
    api_doc_dir = os.path.join(os.environ["ENV_DISTRIB_DIR"],docBaseDir)
    log("Copy the results to the folder:" + sdk_lib_dir)
    if not os.path.exists(sdk_lib_dir):
        os.makedirs(sdk_lib_dir)

    if buildSip:
        try:
            file = SIP_MODULE_NAME + SIP_MODULE_EXT
            shutil.copyfile(os.path.join(build_dir, file), os.path.join(sdk_lib_dir,file))
        except:
            if len(SIP_PRIVATE_MODULE):
                log("WARNING: Unable to copy private sip file (%s)" % os.path.join(build_dir, file))

    shutil.copyfile(os.path.join(build_dir, 'fbx' + SIP_MODULE_EXT), os.path.join(sdk_lib_dir, 'fbx' + SIP_MODULE_EXT))
    shutil.copyfile(os.path.join(fbx_wrapper_dir,"common/FbxCommon.py"), os.path.join(sdk_lib_dir, "FbxCommon.py"))
    pyi_src = os.path.join(build_dir, 'fbx.pyi')
    if os.path.isfile(pyi_src):
        shutil.copyfile(pyi_src, os.path.join(sdk_lib_dir, 'fbx.pyi'))
        log("  .pyi stub generated: fbx.pyi")

    os.chdir(python_dir)

    if test:
        test_python_fbx_examples(fbx_wrapper_dir, build_dir, sdk_lib_dir)

    if doc:
        generate_python_fbx_documentation(python_dir, api_doc_dir)

    # --------------------------------------
    # Clean
    # --------------------------------------
    if buildSip:
        Clean(build_dir)

    sys.exit(0)


if __name__ == '__main__':
    main(sys.argv)
