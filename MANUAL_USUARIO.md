# Manual do usuário — Sistema de Gerenciamento de Biblioteca

## 1. Objetivo e requisitos

O programa cadastra livros e usuários, controla empréstimos, devoluções e renovações e oferece consultas e relatórios. Ele funciona pelo terminal. Para compilar, use um compilador C99, como o GCC. A pasta a partir da qual o programa é executado precisa permitir a criação e a alteração dos arquivos de dados.

## 2. Compilação e execução

Abra um terminal na pasta `Gerenciamento_biblioteca`.

**Windows com GCC e PowerShell**

```powershell
gcc -std=c99 -Wall -Wextra -Wpedantic main.c -o biblioteca.exe
.\biblioteca.exe
```

**Linux ou macOS com GCC disponível**

```sh
gcc -std=c99 -Wall -Wextra -Wpedantic main.c -o biblioteca
./biblioteca
```

No Dev-C++, abra `main.c` em um projeto de console **C** ou como arquivo C independente. Em opções do compilador, acrescente `-std=c99 -Wall -Wextra -Wpedantic` e use **Compilar e Executar**. Para controlar a localização dos arquivos, execute o binário a partir do terminal aberto na pasta desejada. O comando com GCC foi testado no Windows.

## 3. Menus

Digite o número da opção e pressione Enter. Use `0` dentro de um submenu para voltar e `0` no menu principal para salvar e sair.

| Principal | Opções do submenu |
|---|---|
| `1` Gerenciar livros | `1` cadastrar, `2` pesquisar por código, `3` por título, `4` por autor, `5` listar, `6` busca avançada. |
| `2` Gerenciar usuários | `1` cadastrar, `2` pesquisar por matrícula, `3` por nome, `4` listar. |
| `3` Gerenciar empréstimos | `1` emprestar, `2` devolver, `3` listar ativos, `4` renovar. |
| `4` Relatórios e consultas | `1` livros mais emprestados, `2` usuários com empréstimos em atraso. |
| `5` Salvar dados e realizar backup | Grava os registros atuais e atualiza os arquivos de backup. |

## 4. Cadastros e operações

**Livros.** Informe um código inteiro positivo e único, título, autor, editora, ano de publicação e a quantidade disponível. Título, autor e editora são obrigatórios e comportam até 100, 80 e 60 bytes, respectivamente. O ano pode ir de 1 até o ano atual. Se o relógio do sistema estiver indisponível, o limite superior é 9999. A quantidade pode ser zero. O status é calculado pela quantidade disponível.

**Usuários.** Informe uma matrícula inteira positiva e única, nome completo, curso, telefone e data de cadastro. Os campos de texto são obrigatórios e comportam até 100, 50 e 15 bytes, respectivamente. O telefone é armazenado como texto e pode incluir espaços e sinais.

**Datas.** Informe dia, mês e ano em perguntas separadas. O programa aceita datas válidas do calendário gregoriano entre os anos 1 e 9999 e considera anos bissextos.

**Empréstimos.** Informe um código positivo e único para o empréstimo, a matrícula de um usuário cadastrado, o código de um livro com estoque e a data do empréstimo. O prazo é de sete dias corridos. O empréstimo passa a ativo e o estoque diminui em uma unidade.

**Devoluções.** Informe o código de um empréstimo ativo. O programa aumenta o estoque em uma unidade e mantém o empréstimo como devolvido no histórico. Uma segunda devolução do mesmo código é rejeitada.

**Renovações.** Informe o código de um empréstimo ativo. O sistema soma sete dias ao prazo já registrado, inclusive se ele estiver vencido. Não há limite de renovações. Uma renovação preserva o estoque e é recusada se ultrapassar o ano 9999.

## 5. Pesquisas e relatórios

- Por código de livro e matrícula, a pesquisa é exata.
- Por título, autor e nome, a pesquisa procura um trecho do texto e distingue maiúsculas, minúsculas e acentos. Por exemplo, `Alfa` encontra `Acervo Alfa`. A pesquisa por `alfa` retorna apenas textos que tenham essa grafia.
- Na busca avançada, use Enter para ignorar o título ou o autor e digite `0` para ignorar o ano. O livro precisa atender a todos os filtros preenchidos.
- O ranking soma os empréstimos ativos e devolvidos, com desempate pelo código do livro em ordem crescente. A listagem normal conserva a ordem de cadastro.
- O relatório de atrasos usa a data local do computador. Mostra empréstimos ativos com prazo anterior a hoje e o número de dias vencidos. Um empréstimo que vence hoje fica fora desse relatório.

## 6. Arquivos, salvamento e backup

| Dados | Arquivo principal | Cópia automática |
|---|---|---|
| Livros | `livros.txt` | `livros.backup.txt` |
| Usuários | `usuarios.txt` | `usuarios.backup.txt` |
| Empréstimos | `emprestimos.txt` | `emprestimos.backup.txt` |

Os arquivos ficam na pasta de trabalho do programa. Na primeira execução, o acervo começa vazio. O programa salva ao usar a opção `5`, ao sair pelo menu e quando detecta fim da entrada (EOF). Para preservar operações importantes durante uma sessão longa, use a opção `5`.

Cada conjunto tem três arquivos. Durante o salvamento, o programa escreve arquivos `.tmp`, verifica conteúdo, quantidade de registros, identificadores e vínculos e só então troca os destinos. A geração gravada nos três arquivos permite rejeitar um conjunto formado por arquivos de salvamentos diferentes. O backup é atualizado ao salvar, e uma cópia válida é preservada durante a troca quando já existe um conjunto íntegro. O primeiro salvamento grava o backup antes dos arquivos principais.

Ao abrir, o sistema tenta os três principais. Se o conjunto principal estiver incompleto ou inválido, o programa tenta o backup. Um salvamento posterior restaura os arquivos principais quando a pasta permite escrever. Se os dois conjuntos estiverem comprometidos, o programa informa a falha e preserva os arquivos para revisão. Evite abrir várias instâncias na mesma pasta. Para guardar uma cópia externa, copie os seis arquivos com o programa fechado.

## 7. Mensagens e exemplo de uso

- **Inteiro inválido ou opção inválida** · Digite a opção ou o número completo. A entrada `12abc` é rejeitada.
- **Campo obrigatório, linha inválida ou acima do limite** · Volte à opção de cadastro e preencha a linha dentro do limite. Uma validação inválida cancela o cadastro atual.
- **Código ou matrícula já existe** · Use um identificador novo. **Sem exemplares disponíveis** indica que o livro não pode ser emprestado no momento.
- **Erro de gravação ou aviso de backup** · Confira as permissões e o espaço da pasta. Se o programa ainda estiver aberto, tente salvar novamente pela opção `5` após resolver a causa. Quando só o backup é atualizado ou os principais são salvos sem backup, o aviso indica qual cópia contém os dados recentes.
- **Entrada encerrada** · O programa cancela qualquer operação incompleta e tenta salvar as operações concluídas.

**Exemplo com dados fictícios**

1. Entre em Livros e cadastre o código `10`, título `Acervo Alfa`, autor `Autor Modelo`, editora `Editora Exemplo`, ano `2020` e estoque `1`.
2. Volte ao principal e, em Usuários, cadastre a matrícula `20`, nome `Pessoa Ficticia Alfa`, curso `Curso de C`, telefone `00000-0000` e cadastro em `01/02/2024`.
3. Em Empréstimos, use o código `30`, matrícula `20`, livro `10` e data `24/02/2024`. O programa informa prazo em `02/03/2024` e o estoque passa a zero.
4. Renove o empréstimo `30`. O prazo passa para `09/03/2024`. Depois, devolva pelo mesmo código. O estoque volta a um exemplar e o empréstimo aparece no histórico usado pelo ranking.
5. Volte ao menu principal e salve pela opção `5` ou encerre com `0`. Ao reabrir, consulte o livro `10` e o ranking.

## 8. Limitações

- Existem até 100 livros, 100 usuários e 100 empréstimos no histórico. Empréstimos devolvidos continuam ocupando uma posição.
- Em UTF-8, caracteres acentuados podem ocupar mais de um byte. A pesquisa textual utiliza a grafia armazenada e a exibição depende da codificação do terminal.
- As alterações são mantidas em memória entre salvamentos. Uma interrupção abrupta pode perder a sessão ainda não gravada.
- A troca dos três arquivos ocorre em etapas. Em alguns ambientes, é preciso remover o destino antes de renomear. A recuperação usa um conjunto íntegro disponível. Uma queda de energia ou falha que afete os dois conjuntos pode exigir restauração externa.
- O backup local mantém uma cópia rotativa, sem histórico de versões. O programa detecta erros de formato e de vínculo, mas uma edição manual que produza dados de aparência válida pode não ser detectada.

