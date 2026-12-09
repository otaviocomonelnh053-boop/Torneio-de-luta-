# Sistema de Gerenciamento - Torneio de Luta

## Descricao
Sistema em linguagem C para cadastrar participantes e organizar um torneio eliminatorio com 16 competidores: oitavas, quartas, semifinais e final.

## Arquivos do projeto
- `main.c`: menu principal e fluxo do sistema.
- `participante.h` e `participante.c`: estrutura e operacoes de cadastro, listagem, busca, alteracao e exclusao.
- `jogo.h` e `jogo.c`: estrutura e listagem das lutas.
- `torneio.h` e `torneio.c`: etapas e processamento do torneio.
- `arquivo.h` e `arquivo.c`: leitura e gravacao dos arquivos de texto.

## Como compilar
Com GCC instalado, abra o terminal na pasta do projeto e execute:

```bash
gcc main.c participante.c jogo.c torneio.c arquivo.c -o torneio
```

## Como executar
No Windows:
```bash
torneio.exe
```

No Linux:
```bash
./torneio
```

## Armazenamento
O sistema cria e utiliza `participantes.txt` e `jogos.txt` na mesma pasta do programa. Os dados sao carregados ao iniciar e salvos apos as alteracoes e os resultados das lutas.

## Regras do torneio
O torneio exige exatamente 16 participantes ativos. Em cada luta, o usuario informa se o participante 1 ou o participante 2 venceu. O vencedor avanca para a fase seguinte.

## Observacao
O sistema registra as lutas e seus resultados. Ele permite consultar o historico salvo, mas uma nova execucao da opcao "Iniciar torneio" inicia uma nova chave; nao retoma automaticamente uma chave interrompida.
