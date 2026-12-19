@echo off
setlocal
REM TEMPLATE: adapte os comandos ao XDK efetivamente instalado.
if "%XEDK%"=="" (
  echo ERRO: defina XEDK apontando para a instalacao do Xbox 360 XDK.
  exit /b 1
)
if not exist "%XEDK%" (
  echo ERRO: pasta XEDK nao encontrada.
  exit /b 1
)
echo XEDK encontrado em %XEDK%
echo Este script e um ponto de integracao: use o projeto de console Xbox 360
echo criado pela sua versao do XDK e configure compilador, bibliotecas e imagex.
echo Consulte docs/BUILD.md. Nenhum XEX sera declarado pronto sem compilacao real.
exit /b 2
