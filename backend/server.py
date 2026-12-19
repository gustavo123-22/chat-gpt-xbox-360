import os
from fastapi import FastAPI, HTTPException
from pydantic import BaseModel
from openai import OpenAI

app = FastAPI(title="Chat GPT Xbox Backend")
client = OpenAI(api_key=os.environ.get("OPENAI_API_KEY")) if os.environ.get("OPENAI_API_KEY") else None

class ChatRequest(BaseModel):
    conversation_id: str
    project_id: str | None = None
    message: str

@app.get("/health")
def health():
    return {"status": "ok"}

@app.post("/v1/chat")
def chat(req: ChatRequest):
    if client is None:
        raise HTTPException(status_code=503, detail="Configure OPENAI_API_KEY no servidor.")
    if not req.message.strip():
        raise HTTPException(status_code=400, detail="Mensagem vazia.")
    try:
        result = client.responses.create(
            model="gpt-4.1-mini",
            input=req.message
        )
        return {"conversation_id": req.conversation_id, "reply": result.output_text}
    except Exception:
        raise HTTPException(status_code=502, detail="Falha ao consultar o serviço de IA.")
