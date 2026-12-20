# Paciência (Klondike) em C

Projeto de Estruturas de Dados: um jogo de paciência no terminal que usa duas estruturas, uma pilha e uma lista circular duplamente encadeada com sentinela.

# Integrantes

Alysson Artur Bezerra de Melo - RA: 859620\
Arthur Secario Lages - RA: 832270\
Eric Yamaguti Teranisi - RA: 858907\
Pedro Petrucci Ferreira - RA: 859615


# Como compilar e executar
Requisitos: `gcc` e `make`.

    make            # compila o jogo
    ./paciencia     # joga
    make test       # compila e roda os testes
    make clean      # apaga objetos e executáveis

# Como jogar

O objetivo é levar as 52 cartas para as quatro fundações, de Ás a Rei, por naipe.
São 7 colunas com cada coluna contendo de 1 a 7 cartas sendo apenas a primeira virada para cima, assim que a carta é movida do monte a carta oculta é exibida. Um movimento válido é mover uma carta para cima da outra, contanto que elas sejam de corem diferentes e a carta movida seja exatamente uma anterior, caso a coluna esteja vazia só poderá ser ocupado por um rei (K).
Há um monte inicialmente com 24 cartas que podem ser viradas para cima uma por uma, indo para o monte de descarte. A carta de cima do monte de descarte pode ser usada no tabuleiro ou pode ir direto para a fundação. Quando o monte acabar, se houver carta no descarte, o descarte vira o novo monte preservando a sua ordem original.

# Como utilizar a aplicação


| Comando   | Ação                                      |
|-----------|-------------------------------------------|
| `c`       | compra uma carta do monte                 |
| `d N`     | descarte -> coluna N                      |
| `f`       | descarte -> fundação                      |
| `u N`     | coluna N -> fundação                      |
| `m O D Q` | move Q cartas da coluna O para a coluna D |
| `q`       | sair                                      |

C representa o naipe Copas\
O representa o naipe Ouros\
E representa o naipe Espadas\
P representa o naipe Paus

C e O são vermelhos e E e P sao pretos

Carta virada para baixo é representado por '[?]'

# Documentação do projeto
- `src/cartas`: tipo Carta (opaco), regras de empilhamento e texto.
- `src/pilha`: pilha em vetor dinâmico, cresce dobrando a capacidade.
- `src/lista`: lista circular, dupla, com sentinela.
- `src/jogo`: estado e regras da partida.
- `src/main.c`: interface de terminal, usa só a API pública.
- `testes/`: programa de teste de cada módulo.

A documentação da API é gerada com o Doxygen a partir dos comentários dos arquivos `.h` de `src/`.

- Para ver: baixe o projeto (Code > Download ZIP) e abra `docs/html/index.html` no navegador
- Para gerar de novo (requer `doxygen`): `doxygen Doxyfile`

# Histórico de desenvolvimento

Registrado nos commits deste repositório.