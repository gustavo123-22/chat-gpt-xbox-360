# Backend opcional

O Xbox 360 não deve guardar a chave de API. Este servidor de exemplo demonstra o local onde
a autenticação e a chamada ao modelo devem acontecer. Não está ligado ao cliente XDK nesta
versão: falta implementar o transporte HTTP/TLS do lado do console para o contrato abaixo.

## Executar
- Python 3.11+
- `pip install -r requirements.txt`
- Defina `OPENAI_API_KEY` no ambiente do servidor.
- `uvicorn server:app --host 0.0.0.0 --port 8000`

Use HTTPS e autenticação real antes de expor o serviço na internet.
