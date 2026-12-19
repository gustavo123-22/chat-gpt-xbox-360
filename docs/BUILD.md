# Build XEX com XDK

O Xbox 360 XDK é proprietário e não pode ser redistribuído neste ZIP. A instalação varia
entre versões e inclui templates de projeto, compilador, bibliotecas e ferramenta de imagem.

1. Instale/configure legalmente o XDK num Windows compatível.
2. Crie um projeto Xbox 360 Console no Visual Studio/XDK da sua instalação.
3. Adicione `src/main.cpp`, `src/app.cpp`, `src/virtual_keyboard.cpp` e os headers de `include/`.
4. Configure include path para `include/`, bibliotecas Direct3D/Xbox e subsistema Xbox.
5. Gere o executável e empacote para XEX com a ferramenta `imagex` da instalação.
6. Copie o XEX para `build/default.xex` para o workflow publicar o artefato.

O `xdk/build_xex.cmd` interrompe intencionalmente com código 2: sem conhecer a versão
exata do XDK e os caminhos locais, não seria correto inventar uma linha de compilação
que pode produzir um arquivo inválido. Complete o script com os comandos exibidos pelo
template de projeto do seu XDK.
