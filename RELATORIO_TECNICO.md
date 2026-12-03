# Relatório técnico — Sistema de Gerenciamento de Biblioteca

## A. Implementação

A versão inicial salva em disco tinha as quatro estruturas de domínio, o cadastro de livros e um menu com as opções funcionais de cadastro e saída. A leitura do ano e da quantidade de exemplares ignorava falhas. Também era possível avançar com texto truncado ou com campos incompletos.

| Área | Funções principais |
|---|---|
| Inicialização e leitura | `inicializarBiblioteca`, `lerLinha`, `converterInteiro`, `lerInteiro`, `lerTexto`, `lerData` e `dataValida`. |
| Cadastros | `cadastrarLivros` foi revisada. `cadastrarUsuarios` foi adicionada. As duas validam em uma struct temporária e só então atualizam o vetor e o contador. |
| Circulação | `realizarEmprestimo`, `realizarDevolucao`, `renovarEmprestimo`, `acrescentarPrazo` e `listarEmprestimosAtivos`. |
| Consultas | Pesquisa de livros por código, título e autor, de usuários por matrícula e nome e busca avançada com título, autor e ano. |
| Arquivos | `carregarBiblioteca`, `carregarConjunto`, `conferirVinculos`, `gravarConjunto` e `salvarBiblioteca`. |
| Relatórios | `relatorioLivrosMaisEmprestados` e `relatorioUsuariosEmAtraso`. |
| Menus | `main` foi ampliada. Os quatro submenus e `lerOpcaoMenu` foram adicionados. |

As quatro estruturas originais foram mantidas. `struct Biblioteca` reúne os três vetores fixos e seus contadores para facilitar a passagem de parâmetros. Inicializa-se a estrutura antes de ler os arquivos. O carregamento valida cada conjunto completo e mantém o histórico de devoluções. As funções auxiliares têm nomes em português e são declaradas sem `static`.

O único código-fonte de entrega é `main.c`. Também foram criados `MANUAL_USUARIO.md` e este relatório. O backup do código original, os executáveis de teste, os dados fictícios e o script de regressão ficaram em uma pasta temporária fora da entrega.

## B. Aderência à apostila

Referência consultada diretamente. LEAL, Gislaine Camila Lapasini. OLIVEIRA, Pietro Martins de. *Linguagem e Técnicas de Programação*. Maringá, Unicesumar, 2023. ISBN 978-85-459-2427-2. PDF fornecido na tarefa.

| Material conferido | Aplicação no sistema |
|---|---|
| Unidade 1, pp. 32–33, entrada e saída com `printf` e `scanf` | Saída com `printf`. Na entrada, a leitura da linha inteira permite validar também os caracteres que vêm depois do número. |
| Unidades 2 e 3, planos de estudo, condicionais e repetição | Uso de `if`, `else`, `switch`, `for`, `while` e `do while` nos menus, cadastros e consultas. |
| Unidade 4, pp. 111–113 e 126–128, ordenação da bolha, pesquisa sequencial e exercício de cadastro de livros | Vetor de structs e busca sequencial. O ranking usa o método da bolha em um vetor de índices para preservar a ordem dos livros. |
| Unidade 5, p. 152, passagem de parâmetros por endereço | Funções de cadastro recebem o endereço do contador e operações alteram o acervo por um ponteiro para `struct Biblioteca`. |
| Unidade 5, pp. 157–160, abertura, fechamento, leitura e escrita de arquivos e Quadro 9 | Uso de `FILE`, `fopen`, `fclose`, `fgetc`, `fputs`, `feof`, `remove` e `rename`. O programa acrescenta um formato próprio para validar os três conjuntos. |

**Recursos complementares.** O código usa `strtol` para converter o número e obter um ponteiro para o ponto em que termina. Uma entrada como `12abc` deixa letras após esse ponto. `errno` e `ERANGE` detectam valores fora do intervalo de `long`. `INT_MIN` e `INT_MAX` verificam se o resultado cabe em `int` antes da conversão. `time` e `localtime` obtêm a data local. `strstr` busca trechos de texto e `isspace` ajuda a detectar campos em branco. A geração comum entre arquivos, o rodapé e a verificação do conjunto temporário são decisões deste projeto.

## C. Compilação

Comando equivalente a partir de `Gerenciamento_biblioteca`.

```text
gcc -std=c99 -Wall -Wextra -Wpedantic main.c -o biblioteca.exe
```

| Versão | Ambiente | Resultado |
|---|---|---|
| Inicial | GCC 16.2.0, MSYS2 UCRT64 | Sem erros. Quatro avisos de variáveis sem uso, referentes aos vetores e contadores de usuários e empréstimos. |
| Final, a partir do arquivo salvo no workspace | GCC 16.2.0, MSYS2 UCRT64 | Sem erros e sem avisos. |

As etapas A–E foram compiladas e exercitadas separadamente antes de avançar. A etapa F repetiu a regressão completa a partir do `main.c` salvo no workspace. Um teste intermediário falhou porque comparava a caixa da primeira letra do diagnóstico de gravação. A comparação foi corrigida e o teste foi reexecutado.

## D. Matriz de testes

Todos os dados inseridos foram fictícios. Os cenários usaram diretórios isolados e verificaram saídas, códigos de retorno, arquivos gravados e estado após reabertura.

| ID | Cenário | Esperado | Observado | Estado |
|---|---|---|---|---|

| L01 | Cadastro válido de livro | Campos e disponibilidade conferidos na listagem. | Livro 10 e seus campos exibidos, estoque 1 e status disponível. | PASS |
| L02 | Código duplicado | Segundo registro rejeitado. | Uma confirmação e rejeição do código repetido. | PASS |
| L03 | Código negativo ou zero | Ambos rejeitados. | Duas rejeições sem confirmação de cadastro. | PASS |
| L04 | Código com letras, sufixo e estouro | As três entradas rejeitadas e menu recuperado. | Três rejeições, seguidas de um cadastro válido. | PASS |
| L05 | Título, autor e editora vazios | Campos obrigatórios rejeitados sem gravar. | Três mensagens de campo obrigatório, sem cadastro. | PASS |
| L06 | Textos longos e limites exatos | Excesso rejeitado em cada campo e aceitos 100/80/60 bytes. | Os três excessos rejeitados. Um cadastro nos limites aceito. | PASS |
| L07 | Ano inválido e quantidade negativa | Ano zero, futuro e quantidade negativa rejeitados. | Dois anos inválidos e uma quantidade negativa rejeitados. Listagem vazia. | PASS |
| L08 | Capacidade de livros | 100 livros aceitos e 101.º bloqueado. | 100 confirmações e aviso de limite. | PASS |
| U01 | Cadastro válido, nome com espaços e ano bissexto | Dados e data 29/02/2024 exibidos integralmente. | Nome, curso, telefone e 29/02/2024 conferidos na listagem. | PASS |
| U02 | Matrícula repetida, negativa e parcialmente numérica | Todos os casos rejeitados sem afetar o primeiro registro. | Três mensagens de rejeição e uma única confirmação. | PASS |
| U03 | Campos vazios e telefone longo | Nome, curso e telefone vazios e telefone com 16 bytes rejeitados. | Três campos obrigatórios rejeitados e aviso do limite 15. | PASS |
| U04 | Datas inválidas e anos seculares | 31/02/2026 e 29/02/1900 rejeitados. 29/02/2000 aceito. | Duas rejeições e 29/02/2000 no registro listado. | PASS |
| U05 | Cadastros consecutivos e limites exatos | Dois registros preservados. Nome/curso/telefone aceitos com 100/50/15 bytes. | Ambos os registros completos conferidos. | PASS |
| U06 | Capacidade de usuários | 100 matrículas aceitas e cadastro extra bloqueado. | 100 confirmações e aviso de limite. | PASS |
| E01 | Empréstimo válido e estoque | 24/02/2024 gera 02/03/2024. Estoque passa a zero. | Prazo 02/03/2024, estoque zero e status indisponível. | PASS |
| E02 | Usuário ou livro inexistente, e data inválida | Nenhum empréstimo registrado e estoque preservado. | Referências e data rejeitadas. Estoque 1 e lista de ativos vazia. | PASS |
| E03 | Código repetido e falta de exemplares | Ambos rejeitados. Só um empréstimo permanece registrado. | Uma confirmação. Código repetido e falta de estoque rejeitados. | PASS |
| E04 | Prazo muda de ano e excede ano máximo | 28/12/2024 gera 04/01/2025. Prazo além de 9999 é rejeitado. | Prazo 04/01/2025. Segundo pedido rejeitado e estoque 1. | PASS |
| E05 | Capacidade do histórico de empréstimos | Cem registros aceitos, 101.º bloqueado e estoque zerado. | 100 confirmações, aviso de limite e estoque zero. | PASS |
| D01 | Devolução válida, repetida e inexistente | Estoque sobe uma única vez. O histórico permanece. | Uma confirmação, estoque 1, lista de ativos vazia e uma ocorrência no ranking. | PASS |
| D02 | Renovação ativa, devolvida e inexistente | Prazo avança sete dias, estoque não muda e os dois estados inválidos são rejeitados. | Prazo 05/01/2025, estoque zero antes da devolução e duas recusas. | PASS |
| Q01 | Pesquisa e listagem de livros | Código, título, autor e listagem exibem os registros esperados. | Livro 10 em quatro resultados e livro 11 apenas na listagem. | PASS |
| Q02 | Pesquisa e listagem de usuários | Matrícula, nome e listagem exibem os registros esperados. | Ambos os usuários nos resultados correspondentes. | PASS |
| Q03 | Busca avançada, filtros opcionais e ausência de resultado | E lógico entre filtros, resgate apenas dos corretos e diferenciação de caixa. | Um resultado por combinação válida, três buscas de livros vazias e uma de usuários vazia. | PASS |
| Q04 | Empréstimos ativos e lista vazia após devolução | Mostra usuário, livro e prazo. Depois da devolução, lista vazia. | Usuário, livro e empréstimo conferidos. Após devolução, lista vazia. | PASS |
| Q05 | Ranking de ativos e devolvidos após reiniciar | Ordenação decrescente, histórico recuperado e vetor de livros preservado. | Livro 11 com dois empréstimos antes do livro 10 com um. Listagem manteve a ordem original. | PASS |
| Q06 | Atraso ativo, devolvido, futuro e vencimento hoje | Somente empréstimo ativo anterior a hoje aparece com quantidade de dias. | Somente o ativo vencido apareceu com dias em atraso. | PASS |
| A01 | Primeira execução e opção 5 | Acervo vazio e seis arquivos gerados, sem temporários de sucesso. | Mensagem de acervo vazio, seis arquivos e nenhum temporário. | PASS |
| A02 | Reabertura, estoque e devolução persistente | Livro, usuário, prazo, renovação e estoque sobrevivem à reabertura; devolução fica no histórico. | Estoque zero e prazo 09/03/2024 na primeira reabertura. Estoque 1 e histórico preservado na seguinte. | PASS |
| A03 | Arquivo truncado e recuperação automática | Conjunto completo de backup recuperado e principais restaurados ao salvar. | Backup recuperado. Principais iguais às cópias após gravar. | PASS |
| A04 | Gerações divergentes, vínculo inválido e capacidade corrompida | Cada conjunto inconsistente é recusado e o backup usado. | Os três defeitos levaram à recuperação pelo backup. | PASS |
| A05 | Dois conjuntos inválidos ou incompletos | Saída com falha, mensagem clara e arquivos preservados. | Saída 1 e seis arquivos idênticos ao estado anterior à execução. | PASS |
| A06 | Abertura do temporário principal bloqueada | Falha de gravação informada e conjunto anterior preservado. | Saída 1, erro de abertura e seis arquivos preservados. | PASS |
| A07 | Falha no temporário de backup após gravação principal | Dados atuais permanecem legíveis nos principais e há aviso de backup desatualizado. | Diagnóstico de backup incompleto e registro recente lido dos principais. | PASS |
| A08 | Falha durante troca de um arquivo principal | Mistura de gerações recusada na reabertura e último conjunto íntegro recuperado. | Saída 1. Reabertura pelo backup exibiu somente o acervo anterior. | PASS |
| M01 | Navegação, opções inválidas, letras e opção 0 | Acesso a todos os submenus, retorno correto e saída normal. | Quatro submenus, dois erros numéricos, duas opções inválidas e saída normal. | PASS |
| M02 | EOF no menu e durante o cadastro | Fecha sem loop e grava somente os cadastros já completos. | Duas saídas por EOF. O cadastro completo foi mantido e o parcial descartado. | PASS |

| X01 | Dev-C++ e outros sistemas | Compilar e executar com um compilador C99 configurado. | Execução realizada somente com GCC no Windows. | NÃO EXECUTADO |
| X02 | Queda real de energia | Avaliar o comportamento do sistema de arquivos durante a falha. | Foram simulados truncamento, conjunto inconsistente e falhas de abertura e substituição. | NÃO EXECUTADO |

## E. Integridade dos dados

- **Cadastros.** Validações mal sucedidas deixam o contador e os registros existentes intactos. Os cenários verificaram duplicidade, campos no limite e preenchimento da capacidade.
- **Empréstimos.** As referências, a disponibilidade e a data são validadas antes de alterar o livro. Foi verificada a redução de estoque na operação válida e a preservação quando há erro.
- **Devoluções e renovação.** A devolução altera o status uma vez, devolve o exemplar e mantém o histórico. A renovação altera o prazo de um ativo e preserva a quantidade. Os testes de reabertura verificaram o estado persistido.
- **Persistência.** Cada arquivo inclui versão do formato, geração, tipo, quantidade e rodapé. O carregamento confere campos, capacidade, códigos únicos, datas, vínculos, status e o limite de quantidade disponível mais ativos. Um conjunto misturado ou incompleto é recusado.
- **Backup.** Os três temporários são fechados e validados antes da substituição do conjunto. O programa protege um conjunto anterior válido durante a troca e atualiza o backup após salvar os principais. A primeira gravação começa pelo backup. Quando o destino já existe, algumas plataformas exigem remoção antes de `rename`. A troca é feita arquivo por arquivo. Os cenários A03–A08 verificaram recuperação, recusa de conjuntos incoerentes e falhas com preservação de uma cópia íntegra quando disponível.

## F. Atendimento aos critérios do MAPA

Os pesos são os informados no pedido e servem apenas para organizar a revisão.

| Critério | Requisitos | Situação e evidência |
|---|---|---|
| Estruturas de Dados · 25 pontos | Quatro estruturas, vetores e contadores, inicialização, identificadores únicos e estados coerentes. | Implementado e testado. L01–L08, U01–U06, E01–E05 e A01–A04. |
| Menus e Controle de Fluxo · 20 pontos | Menu principal e submenus completos, retorno, opções inválidas, EOF e encerramento. | Implementado e testado. M01–M02 e A01. |
| Funções Modulares · 25 pontos | Cadastros, empréstimos, devoluções, pesquisa e lista de empréstimos ativos. | Implementado e testado. L01–L08, U01–U06, E01–E05, D01 e Q01–Q04. |
| Manipulação de Arquivos · 20 pontos | Gravação, leitura, primeira execução vazia, persistência, validação dos conjuntos e backup automático. | Implementado e testado. A01–A08. |
| Funcionalidades Avançadas · 10 pontos | Ranking com histórico, atrasos, busca multicritério e renovação. | Implementado e testado. D02, Q03, Q05 e Q06. |

## G. Pendências e limitações

- Dev-C++, Linux e macOS não foram executados diretamente. O manual registra a configuração C99 para os ambientes compatíveis.
- A proteção usa duas cópias locais e substituição por etapas. Uma queda de energia real não foi testada. O programa foi projetado para uma instância por pasta. Alterações manuais bem formadas nos arquivos podem passar pela validação.
- O limite é de 100 registros por vetor, incluindo os empréstimos devolvidos. Os limites textuais são em bytes, a comparação diferencia grafia e a exibição depende do terminal.
- O programa salva pela opção `5`, ao sair e no fim da entrada. Uma interrupção abrupta pode perder alterações que ainda estavam em memória.

