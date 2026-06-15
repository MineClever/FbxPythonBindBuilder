@echo off
REM —— 设置 HTTP/HTTPS 代理 —— 

REM 改成你的代理服务器地址和端口
set HTTP_PROXY=http://127.0.0.1:1111
set HTTPS_PROXY=http://127.0.0.1:1111

REM 也可以设置 ALL_PROXY (如 SOCKS5)
REM set ALL_PROXY=socks5://127.0.0.1:1111

REM 可选：指定不走代理的地址
set NO_PROXY=localhost,127.0.0.1

echo Starting Codex CLI with proxy settings...
echo  HTTP_PROXY=%HTTP_PROXY%
echo  HTTPS_PROXY=%HTTPS_PROXY%
echo  NO_PROXY=%NO_PROXY%

REM —— 启动 Codex CLI —— 
codex %*