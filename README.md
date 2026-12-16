# ZeusRecorder 1.0.1

Gravador de tela portátil e nativo para Windows 10/11 (64 bits), pensado para computadores modestos. Sem Electron, .NET, FFmpeg externo ou serviços em segundo plano permanentes.

## Uso
1. Baixe `ZeusRecorder.exe` e execute-o em uma pasta na qual tenha permissão para gravar.
2. Selecione 30 ou 60 FPS, resolução, fonte de áudio e qualidade.
3. Clique **Gravar**, escolha onde salvar o MP4 e, quando terminar, clique **Parar** ou pressione **Ctrl+Shift+F9**.
4. Aguarde a finalização. **Abrir pasta do vídeo** mostra o arquivo gravado.

A resolução inicial é **1080p (1920 × 1080)**. Para um PC fraco, use 30 FPS, qualidade compacta e preferência por hardware; 480p é a alternativa econômica. Se houver perda de quadros, experimente 360p. 60 FPS e Full HD dependem da placa, do driver, do processador e do conteúdo capturado.

O programa grava a tela principal, captura o cursor opcionalmente e utiliza o dispositivo padrão de reprodução e/ou de microfone do Windows. A saída é MP4 com vídeo H.264 e, quando selecionado, áudio AAC. O modo Sistema + microfone mistura as fontes em uma única faixa estéreo.

### Atualizações
O programa consulta a última release pública de `Adonias864/ZeusRecorder` no GitHub na inicialização e através de **Verificar atualizações**. Ele identifica tags estáveis na forma `vX.Y.Z`. Ao encontrar versão mais nova, oferece download com confirmação, verifica SHA-256 do executável usando o arquivo de checksum da mesma release, encerra e substitui a cópia atual. O computador precisa de acesso HTTPS ao GitHub e permissão de escrita na pasta do executável. Não desative a proteção do Windows.

### Limitações desta primeira versão
- A versão 1.0.1 corrige a abertura da interface e usa o linker padrão do MinGW-w64. O GitHub Actions exige aprovação do teste de inicialização em Windows antes de publicar. A captura e o áudio ainda precisam ser testados em um PC real.
- A captura usa GDI e conversão NV12; Media Foundation pode utilizar o codificador H.264 de hardware quando o driver disponibiliza um transformador compatível. Não há garantia de 60 FPS em todo equipamento.
- Windows N pode exigir o Media Feature Pack. A tela de login, conteúdo protegido e alguns jogos em tela cheia exclusiva podem não ser capturáveis.
- O arquivo MP4 precisa ser finalizado normalmente; desligamento abrupto ou falha pode deixá-lo inválido. O programa não é assinado digitalmente.
- Não há upload de gravações. A comunicação de rede é apenas para consultar e baixar atualizações.

## Desenvolvimento
O projeto usa C freestanding e APIs nativas do Windows. Para compilar em Linux x86-64 com GCC, GNU binutils e Python 3:

```sh
python3 build_native.py ZeusRecorder.exe
gcc -fshort-wchar -fno-builtin -O2 test_core.c -o build/test_core
./build/test_core
sha256sum ZeusRecorder.exe > ZeusRecorder.exe.sha256
```

O script usa o compilador x86_64-w64-mingw32-gcc e windres para produzir um PE32+ x64 com ícone e manifesto; instale o pacote gcc-mingw-w64-x86-64 e binutils-mingw-w64-x86-64. A versão é definida em `recorder.c`.

Para publicar uma nova versão: atualize a constante VERSION em `recorder.c`, faça os testes e envie o commit ao branch main. O workflow também suporta tags de versão. O workflow gera a release com os assets `ZeusRecorder.exe` e `ZeusRecorder.exe.sha256`. O atualizador só oferece versões numericamente superiores. O SHA-256 protege a integridade do download, mas não substitui assinatura de código.
