@set FBXSDK_ROOT=D:\_Code_Here\FbxPythonBindings\FBX SDK\2020.2.1
@set SIP_ROOT=D:\_Code_Here\FbxPythonBindings\fbxpythonbindings\sip_4_19_8
@set TOOL_PATH=D:\_Code_Here\FbxPythonBindings\fbxpythonbindings\win_flex_bison-2.5.25
@set path=%TOOL_PATH%;%path%

@set VS140COMNTOOLS=H:\Program Files\Microsoft Visual Studio\2022\Community\Common7\Tools
@set pythonExe="C:\Program Files\Python39\python3.exe"
%pythonExe% D:\_Code_Here\FbxPythonBindings\fbxpythonbindings\2020_3_1\PythonBindings.py Python3_x64 buildsip doc test

@pause