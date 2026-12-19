# Chat GPT — Xbox 360 | Projeto-fonte

Projeto de cliente para Xbox 360 em C++/XDK, com interface 720p, navegação por controle,
teclado virtual, conversas e projetos locais, além de uma API intermediária opcional.

> **Transparência:** este ZIP contém o projeto-fonte e a estrutura de build. Ele não contém
> o Xbox 360 XDK (SDK proprietário), um `default.xex` pré-compilado ou credenciais de API.
> Não é o aplicativo oficial do ChatGPT. Para obter respostas reais, configure o backend
> incluído e implemente/valide o transporte HTTP no ambiente XDK disponível.

## O que está incluído
- App C++ organizado em módulos: entrada, teclado virtual, dados de conversas/projetos e renderização.
- UI 1280×720 com painel lateral, área de conversa, campo de mensagem e teclado na tela.
- Teclas virtuais selecionáveis pelo D-pad e analógico; A seleciona, B apaga, X troca seção,
  Y cria conversa, Start envia, Back limpa o campo.
- Histórico e projetos em memória nesta versão-base. O módulo de armazenamento tem pontos de
  extensão para persistência em USB/HDD.
- Backend FastAPI de exemplo que mantém a chave de IA no servidor.
- GitHub Actions para runner Windows próprio com XDK instalado.
- Guia de build e checklist de teste.

## Requisitos para gerar XEX
1. Windows com Xbox 360 XDK instalado e licenciado, incluindo compilador, bibliotecas e ferramentas.
2. Runner self-hosted do GitHub Actions com labels `self-hosted`, `windows`, `xdk`.
3. Ajustar `xdk/build_xex.cmd` aos caminhos e ferramentas da versão do seu XDK. Os comandos
   de empacotamento variam conforme a instalação/versão; o ZIP não finge que o XEX foi gerado.
4. Rodar o workflow `Build Xbox 360` e baixar o artefato se a compilação terminar com sucesso.

**Só pelo celular/GitHub não é possível compilar nativamente um XEX sem uma máquina/runner
que tenha o XDK instalado.** Você pode enviar o ZIP ao GitHub pelo Android e disparar o workflow.

## Instalação no GitHub pelo celular
1. Crie um repositório vazio chamado `chat-gpt`.
2. Extraia este ZIP e envie o conteúdo mantendo as pastas (não envie apenas o ZIP dentro do repo).
3. Abra Actions e execute `Build Xbox 360` depois de configurar o runner XDK.
4. Baixe o artefato `ChatGPT-Xbox360-XEX` quando o job ficar verde.

## Backend de IA
Leia `backend/README.md`. A chave fica como variável de ambiente no servidor; nunca no código C++,
no XEX ou no repositório público.

## Marca
A interface usa o nome textual “Chat GPT” e um símbolo abstrato temporário. Para usar a marca oficial,
adicione um recurso de marca obtido de fonte oficial e respeite as diretrizes aplicáveis. Não incluímos
arquivos de marca proprietários neste ZIP.
