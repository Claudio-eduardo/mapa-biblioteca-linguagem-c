#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <limits.h>
#include <errno.h>
#include <ctype.h>
#include <time.h>
#ifdef _WIN32
#include <direct.h>
#else
#include <sys/stat.h>
#include <unistd.h>
#endif

#define CAPACIDADE 100
#define ANO_MAXIMO 9999
#define PRAZO_EMPRESTIMO 7

//Estrutura dos livros
struct Livro{
    int codigo;
    char titulo[101];
    char autor[81];
    char editora[61];
    int ano;
    int num_exemplares;
    int status; // 0 sem exemplares disponiveis e 1 com exemplares disponiveis
};

//Estrutura para armazenar datas
struct Data{
    int dia;
    int mes;
    int ano;
};

//Estrutura dos usuarios
struct Usuario{
    int matricula;
    char nome[101];
    char curso[51];
    char telefone[16];
    struct Data dataCadastro;
};

//Estrutura de emprestimos
struct Emprestimo{
    int emp_codigo;
    int matriculaUsuario;
    int codigoLivro;
    struct Data dataEmprestimo;
    struct Data dataPrevistaDevolucao;
    int status; // 0 devolvido e 1 ativo
};

struct Biblioteca{
    // Para cadastrar varios livros precisamos de uma struct combinada com um vetor.
    struct Livro livros[CAPACIDADE];
    int totalLivros;
    // Armazenamento dos usuarios
    struct Usuario usuarios[CAPACIDADE];
    int totalUsuarios;
    // Armazenamento dos emprestimos
    struct Emprestimo emprestimos[CAPACIDADE];
    int totalEmprestimos;
};

void inicializarBiblioteca(struct Biblioteca *biblioteca){
    struct Biblioteca vazia = {0};
    *biblioteca = vazia;
}

// Le uma linha inteira e descarta o excesso. Retorna 1 se valida, 0 se invalida e -1 no EOF ou erro.
int lerLinha(FILE *entrada, char texto[], size_t tamanho){
    size_t usados = 0;
    int caractere;
    int leu = 0;
    int invalida = 0;
    int retorno = 0;

    while((caractere = fgetc(entrada)) != EOF && caractere != '\n'){
        leu = 1;
        // Aceita CRLF de arquivos editados em outro sistema, mas rejeita CR no meio da linha.
        if(retorno){
            invalida = 1;
        }
        if(caractere == '\r'){
            retorno = 1;
        }else if(caractere == '\0' || usados == tamanho - 1){
            invalida = 1;
        }else{
            texto[usados] = (char)caractere;
            usados++;
        }
    }
    texto[usados] = '\0';

    if(ferror(entrada) || (!leu && caractere == EOF)){
        return -1;
    }
    return !invalida;
}

int textoPreenchido(const char *texto){
    for(int i = 0; texto[i] != '\0'; i++){
        if(!isspace((unsigned char)texto[i])){
            return 1;
        }
    }
    return 0;
}

// strtol indica onde o numero termina e se ele ultrapassou o intervalo de long.
int converterInteiro(const char *texto, int *numero){
    char *fim;
    errno = 0;
    long valor = strtol(texto, &fim, 10);

    // Verifica tambem o intervalo de int antes de guardar o valor.
    if(errno == ERANGE || fim == texto || valor < INT_MIN || valor > INT_MAX){
        return 0;
    }
    if(textoPreenchido(fim)){
        return 0;
    }

    *numero = (int)valor;
    return 1;
}

int lerInteiro(const char *mensagem, int *numero){
    char texto[64];
    printf("%s", mensagem);
    fflush(stdout);
    int resultado = lerLinha(stdin, texto, sizeof texto);
    if(resultado < 0){
        return -1;
    }
    if(resultado == 0 || !converterInteiro(texto, numero)){
        puts("Erro: digite um numero inteiro valido.");
        return 0;
    }
    return 1;
}

int lerTexto(const char *mensagem, char texto[], size_t tamanho, int obrigatorio){
    printf("%s", mensagem);
    fflush(stdout);
    int resultado = lerLinha(stdin, texto, tamanho);
    if(resultado < 0){
        return 0;
    }
    if(resultado == 0){
        printf("Erro: linha invalida ou acima do limite de %zu caracteres.\n", tamanho - 1);
        return 0;
    }
    if(!textoPreenchido(texto)){
        texto[0] = '\0';
        if(obrigatorio){
            puts("Erro: este campo e obrigatorio.");
            return 0;
        }
    }
    return 1;
}

int diasNoMes(int mes, int ano){
    int dias[] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    if(mes == 2 && (ano % 400 == 0 || (ano % 4 == 0 && ano % 100 != 0))){
        return 29;
    }
    return dias[mes - 1];
}

int dataValida(struct Data data){
    return data.ano >= 1 && data.ano <= ANO_MAXIMO && data.mes >= 1 &&
           data.mes <= 12 && data.dia >= 1 && data.dia <= diasNoMes(data.mes, data.ano);
}

int lerData(struct Data *data){
    if(lerInteiro("Dia: ", &data->dia) != 1 ||
       lerInteiro("Mes: ", &data->mes) != 1 ||
       lerInteiro("Ano: ", &data->ano) != 1){
        return 0;
    }
    if(!dataValida(*data)){
        puts("Erro: data invalida.");
        return 0;
    }
    return 1;
}

int obterDataAtual(struct Data *data){
    time_t agora = time(NULL);
    if(agora == (time_t)-1){
        return 0;
    }
    struct tm *calendario = localtime(&agora);
    if(calendario == NULL || calendario->tm_year < -1899 || calendario->tm_year > ANO_MAXIMO - 1900){
        return 0;
    }
    data->dia = calendario->tm_mday;
    data->mes = calendario->tm_mon + 1;
    data->ano = calendario->tm_year + 1900;
    return dataValida(*data);
}

int limiteAnoPublicacao(void){
    struct Data hoje;
    if(obterDataAtual(&hoje)){
        return hoje.ano;
    }
    return ANO_MAXIMO;
}

int anoPublicacaoValido(int ano, int ultimoAno){
    return ano >= 1 && ano <= ultimoAno;
}

int localizarLivro(const struct Livro livros[], int totalLivros, int codigo){
    for(int i = 0; i < totalLivros; i++){
        if(livros[i].codigo == codigo){
            return i;
        }
    }
    return -1;
}

int localizarUsuario(const struct Usuario usuarios[], int totalUsuarios, int matricula){
    for(int i = 0; i < totalUsuarios; i++){
        if(usuarios[i].matricula == matricula){
            return i;
        }
    }
    return -1;
}

int localizarEmprestimo(const struct Emprestimo emprestimos[], int totalEmprestimos, int codigo){
    for(int i = 0; i < totalEmprestimos; i++){
        if(emprestimos[i].emp_codigo == codigo){
            return i;
        }
    }
    return -1;
}

// Funcao para cadastrar livros, recebendo o vetor e o endereco do contador.
void cadastrarLivros(struct Livro livros[], int *totalLivros){
    struct Livro novoLivro = {0};

    if(*totalLivros >= CAPACIDADE){
        puts("Limite de livros atingido.");
        return;
    }

    // Entrada do codigo do livro e verificacao de duplicidade.
    if(lerInteiro("Digite o codigo do livro: ", &novoLivro.codigo) != 1){
        return;
    }
    if(novoLivro.codigo <= 0){
        puts("Erro: o codigo deve ser positivo.");
        return;
    }
    if(localizarLivro(livros, *totalLivros, novoLivro.codigo) >= 0){
        puts("Erro: este codigo de livro ja existe.");
        return;
    }

    // Entrada do titulo, autor, editora e ano de publicacao.
    if(!lerTexto("Digite o titulo do livro: ", novoLivro.titulo, sizeof novoLivro.titulo, 1) ||
       !lerTexto("Digite o autor do livro: ", novoLivro.autor, sizeof novoLivro.autor, 1) ||
       !lerTexto("Digite a editora do livro: ", novoLivro.editora, sizeof novoLivro.editora, 1) ||
       lerInteiro("Digite o ano de publicacao: ", &novoLivro.ano) != 1){
        return;
    }
    int ultimoAno = limiteAnoPublicacao();
    if(!anoPublicacaoValido(novoLivro.ano, ultimoAno)){
        printf("Erro: o ano de publicacao deve estar entre 1 e %d.\n", ultimoAno);
        return;
    }

    // Entrada do numero de exemplares disponiveis.
    if(lerInteiro("Digite o numero de exemplares disponiveis: ", &novoLivro.num_exemplares) != 1){
        return;
    }
    if(novoLivro.num_exemplares < 0){
        puts("Erro: a quantidade de exemplares nao pode ser negativa.");
        return;
    }

    // Status do livro e atualizacao da quantidade de livros cadastrados.
    novoLivro.status = novoLivro.num_exemplares > 0;
    livros[*totalLivros] = novoLivro;
    (*totalLivros)++;
    puts("Livro cadastrado com sucesso!");
}

void cadastrarUsuarios(struct Usuario usuarios[], int *totalUsuarios){
    struct Usuario novoUsuario = {0};
    if(*totalUsuarios >= CAPACIDADE){
        puts("Limite de usuarios atingido.");
        return;
    }
    if(lerInteiro("Digite a matricula do usuario: ", &novoUsuario.matricula) != 1){
        return;
    }
    if(novoUsuario.matricula <= 0){
        puts("Erro: a matricula deve ser positiva.");
        return;
    }
    if(localizarUsuario(usuarios, *totalUsuarios, novoUsuario.matricula) >= 0){
        puts("Erro: esta matricula ja existe.");
        return;
    }
    if(!lerTexto("Digite o nome completo: ", novoUsuario.nome, sizeof novoUsuario.nome, 1) ||
       !lerTexto("Digite o curso: ", novoUsuario.curso, sizeof novoUsuario.curso, 1) ||
       !lerTexto("Digite o telefone: ", novoUsuario.telefone, sizeof novoUsuario.telefone, 1)){
        return;
    }
    puts("Data de cadastro:");
    if(!lerData(&novoUsuario.dataCadastro)){
        return;
    }

    usuarios[*totalUsuarios] = novoUsuario;
    (*totalUsuarios)++;
    puts("Usuario cadastrado com sucesso!");
}

int compararDatas(struct Data primeira, struct Data segunda){
    if(primeira.ano != segunda.ano){
        return primeira.ano - segunda.ano;
    }
    if(primeira.mes != segunda.mes){
        return primeira.mes - segunda.mes;
    }
    return primeira.dia - segunda.dia;
}

void mostrarData(struct Data data){
    printf("%02d/%02d/%04d", data.dia, data.mes, data.ano);
}

// Usado no emprestimo e na renovacao para atravessar meses e anos corretamente.
int acrescentarPrazo(struct Data data, struct Data *resultado){
    for(int i = 0; i < PRAZO_EMPRESTIMO; i++){
        data.dia++;
        if(data.dia > diasNoMes(data.mes, data.ano)){
            data.dia = 1;
            data.mes++;
            if(data.mes == 13){
                if(data.ano == ANO_MAXIMO){
                    return 0;
                }
                data.mes = 1;
                data.ano++;
            }
        }
    }
    *resultado = data;
    return 1;
}

void realizarEmprestimo(struct Biblioteca *biblioteca){
    struct Emprestimo novoEmprestimo = {0};
    if(biblioteca->totalEmprestimos >= CAPACIDADE){
        puts("Limite de emprestimos atingido.");
        return;
    }
    if(lerInteiro("Digite o codigo do emprestimo: ", &novoEmprestimo.emp_codigo) != 1){
        return;
    }
    if(novoEmprestimo.emp_codigo <= 0){
        puts("Erro: o codigo deve ser positivo.");
        return;
    }
    if(localizarEmprestimo(biblioteca->emprestimos, biblioteca->totalEmprestimos, novoEmprestimo.emp_codigo) >= 0){
        puts("Erro: este codigo de emprestimo ja existe.");
        return;
    }

    if(lerInteiro("Digite a matricula do usuario: ", &novoEmprestimo.matriculaUsuario) != 1){
        return;
    }
    if(localizarUsuario(biblioteca->usuarios, biblioteca->totalUsuarios, novoEmprestimo.matriculaUsuario) < 0){
        puts("Erro: usuario nao encontrado.");
        return;
    }
    if(lerInteiro("Digite o codigo do livro: ", &novoEmprestimo.codigoLivro) != 1){
        return;
    }
    int indice = localizarLivro(biblioteca->livros, biblioteca->totalLivros, novoEmprestimo.codigoLivro);
    if(indice < 0){
        puts("Erro: livro nao encontrado.");
        return;
    }
    struct Livro *livro = &biblioteca->livros[indice];
    if(livro->num_exemplares <= 0){
        puts("Erro: livro sem exemplares disponiveis.");
        return;
    }

    puts("Data do emprestimo:");
    if(!lerData(&novoEmprestimo.dataEmprestimo)){
        return;
    }
    if(!acrescentarPrazo(novoEmprestimo.dataEmprestimo, &novoEmprestimo.dataPrevistaDevolucao)){
        puts("Erro: prazo ultrapassa o ultimo ano aceito.");
        return;
    }

    novoEmprestimo.status = 1;
    biblioteca->emprestimos[biblioteca->totalEmprestimos] = novoEmprestimo;
    biblioteca->totalEmprestimos++;
    livro->num_exemplares--;
    livro->status = livro->num_exemplares > 0;
    printf("Emprestimo realizado. Devolucao prevista: ");
    mostrarData(novoEmprestimo.dataPrevistaDevolucao);
    putchar('\n');
}

int solicitarEmprestimoAtivo(const struct Biblioteca *biblioteca){
    int codigo;
    if(lerInteiro("Digite o codigo do emprestimo: ", &codigo) != 1){
        return -1;
    }
    int indice = localizarEmprestimo(biblioteca->emprestimos, biblioteca->totalEmprestimos, codigo);
    if(indice < 0){
        puts("Erro: emprestimo nao encontrado.");
        return -1;
    }
    if(biblioteca->emprestimos[indice].status != 1){
        puts("Erro: emprestimo ja devolvido.");
        return -1;
    }
    return indice;
}

void realizarDevolucao(struct Biblioteca *biblioteca){
    int indice = solicitarEmprestimoAtivo(biblioteca);
    if(indice < 0){
        return;
    }

    struct Emprestimo *emprestimo = &biblioteca->emprestimos[indice];
    int indiceLivro = localizarLivro(biblioteca->livros, biblioteca->totalLivros, emprestimo->codigoLivro);
    if(indiceLivro < 0){
        puts("Erro: livro associado nao encontrado.");
        return;
    }
    struct Livro *livro = &biblioteca->livros[indiceLivro];
    if(livro->num_exemplares == INT_MAX){
        puts("Erro: quantidade de exemplares fora do limite.");
        return;
    }

    emprestimo->status = 0;
    livro->num_exemplares++;
    livro->status = 1;
    puts("Devolucao realizada.");
}

void renovarEmprestimo(struct Biblioteca *biblioteca){
    int indice = solicitarEmprestimoAtivo(biblioteca);
    if(indice < 0){
        return;
    }

    struct Emprestimo *emprestimo = &biblioteca->emprestimos[indice];
    struct Data novoPrazo;
    if(!acrescentarPrazo(emprestimo->dataPrevistaDevolucao, &novoPrazo)){
        puts("Erro: prazo ultrapassa o ultimo ano aceito.");
        return;
    }

    emprestimo->dataPrevistaDevolucao = novoPrazo;
    printf("Emprestimo renovado. Nova devolucao prevista: ");
    mostrarData(novoPrazo);
    putchar('\n');
}

// Converte a data em uma contagem de dias para medir prazos e atrasos.
long numeroDoDia(struct Data data){
    long anosCompletos = data.ano - 1L;
    long dias = anosCompletos * 365 + anosCompletos / 4 - anosCompletos / 100 + anosCompletos / 400;
    for(int mes = 1; mes < data.mes; mes++){
        dias += diasNoMes(mes, data.ano);
    }
    return dias + data.dia;
}

void mostrarLivro(const struct Livro *livro){
    printf("Livro %d | %s | Autor: %s | Editora: %s | Ano: %d | Exemplares disponiveis: %d | %s\n",
           livro->codigo, livro->titulo, livro->autor, livro->editora, livro->ano,
           livro->num_exemplares, livro->status ? "Disponivel" : "Indisponivel");
}

void mostrarUsuario(const struct Usuario *usuario){
    printf("Usuario %d | %s | Curso: %s | Telefone: %s | Cadastro: ",
           usuario->matricula, usuario->nome, usuario->curso, usuario->telefone);
    mostrarData(usuario->dataCadastro);
    putchar('\n');
}

void mostrarEmprestimo(const struct Biblioteca *biblioteca, const struct Emprestimo *emprestimo){
    int usuario = localizarUsuario(biblioteca->usuarios, biblioteca->totalUsuarios, emprestimo->matriculaUsuario);
    int livro = localizarLivro(biblioteca->livros, biblioteca->totalLivros, emprestimo->codigoLivro);
    printf("Emprestimo %d | Usuario %d (%s) | Livro %d (%s) | Emprestado em: ",
           emprestimo->emp_codigo, emprestimo->matriculaUsuario,
           usuario >= 0 ? biblioteca->usuarios[usuario].nome : "nao encontrado",
           emprestimo->codigoLivro, livro >= 0 ? biblioteca->livros[livro].titulo : "nao encontrado");
    mostrarData(emprestimo->dataEmprestimo);
    printf(" | Devolucao prevista: ");
    mostrarData(emprestimo->dataPrevistaDevolucao);
    putchar('\n');
}

void pesquisarLivroPorCodigo(const struct Biblioteca *biblioteca){
    int codigo;
    if(lerInteiro("Digite o codigo do livro: ", &codigo) != 1){
        return;
    }
    int indice = localizarLivro(biblioteca->livros, biblioteca->totalLivros, codigo);
    if(indice < 0){
        puts("Nenhum livro encontrado.");
        return;
    }
    mostrarLivro(&biblioteca->livros[indice]);
}

// strstr procura um trecho do texto e diferencia maiusculas de minusculas.
// Uma string vazia deixa o criterio sem filtro.
void mostrarLivrosFiltrados(const struct Biblioteca *biblioteca, const char *titulo,
                            const char *autor, int ano){
    int encontrados = 0;
    for(int i = 0; i < biblioteca->totalLivros; i++){
        const struct Livro *livro = &biblioteca->livros[i];
        if(strstr(livro->titulo, titulo) != NULL && strstr(livro->autor, autor) != NULL &&
           (ano == 0 || livro->ano == ano)){
            mostrarLivro(livro);
            encontrados++;
        }
    }
    if(encontrados == 0){
        puts("Nenhum livro encontrado.");
    }
}

void pesquisarLivroPorTitulo(const struct Biblioteca *biblioteca){
    char titulo[101];
    if(lerTexto("Digite parte do titulo: ", titulo, sizeof titulo, 1)){
        mostrarLivrosFiltrados(biblioteca, titulo, "", 0);
    }
}

void pesquisarLivroPorAutor(const struct Biblioteca *biblioteca){
    char autor[81];
    if(lerTexto("Digite parte do autor: ", autor, sizeof autor, 1)){
        mostrarLivrosFiltrados(biblioteca, "", autor, 0);
    }
}

void buscaAvancada(const struct Biblioteca *biblioteca){
    char titulo[101];
    char autor[81];
    int ano;
    if(!lerTexto("Titulo (Enter para ignorar): ", titulo, sizeof titulo, 0) ||
       !lerTexto("Autor (Enter para ignorar): ", autor, sizeof autor, 0) ||
       lerInteiro("Ano (0 para ignorar): ", &ano) != 1){
        return;
    }
    if(ano < 0 || ano > ANO_MAXIMO){
        puts("Erro: ano invalido.");
        return;
    }
    mostrarLivrosFiltrados(biblioteca, titulo, autor, ano);
}

void pesquisarUsuarioPorMatricula(const struct Biblioteca *biblioteca){
    int matricula;
    if(lerInteiro("Digite a matricula do usuario: ", &matricula) != 1){
        return;
    }
    int indice = localizarUsuario(biblioteca->usuarios, biblioteca->totalUsuarios, matricula);
    if(indice < 0){
        puts("Nenhum usuario encontrado.");
        return;
    }
    mostrarUsuario(&biblioteca->usuarios[indice]);
}

void mostrarUsuariosFiltrados(const struct Biblioteca *biblioteca, const char *nome){
    int encontrados = 0;
    for(int i = 0; i < biblioteca->totalUsuarios; i++){
        if(strstr(biblioteca->usuarios[i].nome, nome) != NULL){
            mostrarUsuario(&biblioteca->usuarios[i]);
            encontrados++;
        }
    }
    if(encontrados == 0){
        puts("Nenhum usuario encontrado.");
    }
}

void pesquisarUsuarioPorNome(const struct Biblioteca *biblioteca){
    char nome[101];
    if(lerTexto("Digite parte do nome: ", nome, sizeof nome, 1)){
        mostrarUsuariosFiltrados(biblioteca, nome);
    }
}

void listarEmprestimosAtivos(const struct Biblioteca *biblioteca){
    int encontrados = 0;
    for(int i = 0; i < biblioteca->totalEmprestimos; i++){
        if(biblioteca->emprestimos[i].status == 1){
            mostrarEmprestimo(biblioteca, &biblioteca->emprestimos[i]);
            encontrados++;
        }
    }
    if(encontrados == 0){
        puts("Nenhum emprestimo ativo.");
    }
}

enum TipoArquivo { ARQUIVO_LIVROS, ARQUIVO_USUARIOS, ARQUIVO_EMPRESTIMOS, TOTAL_ARQUIVOS };

const char *nomeArquivo(enum TipoArquivo tipo, int backup){
    const char *nomes[] = {"livros.txt", "usuarios.txt", "emprestimos.txt"};
    const char *copias[] = {"livros.backup.txt", "usuarios.backup.txt", "emprestimos.backup.txt"};
    if(backup){
        return copias[tipo];
    }
    return nomes[tipo];
}

int lerInteiroArquivo(FILE *arquivo, int *numero){
    char texto[64];
    return lerLinha(arquivo, texto, sizeof texto) == 1 && converterInteiro(texto, numero);
}

int lerTextoArquivo(FILE *arquivo, char texto[], size_t tamanho){
    return lerLinha(arquivo, texto, tamanho) == 1 && textoPreenchido(texto);
}

int lerDataArquivo(FILE *arquivo, struct Data *data){
    return lerInteiroArquivo(arquivo, &data->dia) && lerInteiroArquivo(arquivo, &data->mes) &&
           lerInteiroArquivo(arquivo, &data->ano) && dataValida(*data);
}

int lerLivroArquivo(FILE *arquivo, struct Biblioteca *biblioteca){
    struct Livro livro = {0};
    if(!lerInteiroArquivo(arquivo, &livro.codigo) || livro.codigo <= 0 ||
       !lerTextoArquivo(arquivo, livro.titulo, sizeof livro.titulo) ||
       !lerTextoArquivo(arquivo, livro.autor, sizeof livro.autor) ||
       !lerTextoArquivo(arquivo, livro.editora, sizeof livro.editora) ||
       !lerInteiroArquivo(arquivo, &livro.ano) || !anoPublicacaoValido(livro.ano, limiteAnoPublicacao()) ||
       !lerInteiroArquivo(arquivo, &livro.num_exemplares) || livro.num_exemplares < 0 ||
       !lerInteiroArquivo(arquivo, &livro.status) || livro.status != (livro.num_exemplares > 0) ||
       localizarLivro(biblioteca->livros, biblioteca->totalLivros, livro.codigo) >= 0){
        return 0;
    }
    biblioteca->livros[biblioteca->totalLivros] = livro;
    biblioteca->totalLivros++;
    return 1;
}

int lerUsuarioArquivo(FILE *arquivo, struct Biblioteca *biblioteca){
    struct Usuario usuario = {0};
    if(!lerInteiroArquivo(arquivo, &usuario.matricula) || usuario.matricula <= 0 ||
       !lerTextoArquivo(arquivo, usuario.nome, sizeof usuario.nome) ||
       !lerTextoArquivo(arquivo, usuario.curso, sizeof usuario.curso) ||
       !lerTextoArquivo(arquivo, usuario.telefone, sizeof usuario.telefone) ||
       !lerDataArquivo(arquivo, &usuario.dataCadastro) ||
       localizarUsuario(biblioteca->usuarios, biblioteca->totalUsuarios, usuario.matricula) >= 0){
        return 0;
    }
    biblioteca->usuarios[biblioteca->totalUsuarios] = usuario;
    biblioteca->totalUsuarios++;
    return 1;
}

int lerEmprestimoArquivo(FILE *arquivo, struct Biblioteca *biblioteca){
    struct Emprestimo emprestimo = {0};
    if(!lerInteiroArquivo(arquivo, &emprestimo.emp_codigo) || emprestimo.emp_codigo <= 0 ||
       !lerInteiroArquivo(arquivo, &emprestimo.matriculaUsuario) || emprestimo.matriculaUsuario <= 0 ||
       !lerInteiroArquivo(arquivo, &emprestimo.codigoLivro) || emprestimo.codigoLivro <= 0 ||
       !lerDataArquivo(arquivo, &emprestimo.dataEmprestimo) ||
       !lerDataArquivo(arquivo, &emprestimo.dataPrevistaDevolucao) ||
       !lerInteiroArquivo(arquivo, &emprestimo.status) ||
       (emprestimo.status != 0 && emprestimo.status != 1) ||
       localizarEmprestimo(biblioteca->emprestimos, biblioteca->totalEmprestimos, emprestimo.emp_codigo) >= 0){
        return 0;
    }

    long prazo = numeroDoDia(emprestimo.dataPrevistaDevolucao) - numeroDoDia(emprestimo.dataEmprestimo);
    if(prazo < PRAZO_EMPRESTIMO || prazo % PRAZO_EMPRESTIMO != 0){
        return 0;
    }
    biblioteca->emprestimos[biblioteca->totalEmprestimos] = emprestimo;
    biblioteca->totalEmprestimos++;
    return 1;
}

int conferirVinculos(const struct Biblioteca *biblioteca){
    int ativos[CAPACIDADE] = {0};
    for(int i = 0; i < biblioteca->totalEmprestimos; i++){
        const struct Emprestimo *emprestimo = &biblioteca->emprestimos[i];
        int livro = localizarLivro(biblioteca->livros, biblioteca->totalLivros, emprestimo->codigoLivro);
        if(livro < 0 ||
           localizarUsuario(biblioteca->usuarios, biblioteca->totalUsuarios, emprestimo->matriculaUsuario) < 0){
            return 0;
        }
        if(emprestimo->status == 1){
            ativos[livro]++;
        }
    }
    for(int i = 0; i < biblioteca->totalLivros; i++){
        if(biblioteca->livros[i].num_exemplares > INT_MAX - ativos[i]){
            return 0;
        }
    }
    return 1;
}

// Cada arquivo tem versao do formato, geracao da gravacao, tipo, quantidade e um rodape.
int carregarArquivo(const char *nome, enum TipoArquivo tipo, struct Biblioteca *biblioteca, int *geracao){
    errno = 0;
    FILE *arquivo = fopen(nome, "rb");
    if(arquivo == NULL){
        if(errno == ENOENT){
            return 0;
        }
        return -1;
    }

    char linha[32];
    int tipoLido;
    int total;
    int valido = lerLinha(arquivo, linha, sizeof linha) == 1 && strcmp(linha, "BIBLIOTECA 1") == 0 &&
                 lerInteiroArquivo(arquivo, geracao) && *geracao > 0;
    valido = valido && lerInteiroArquivo(arquivo, &tipoLido) && tipoLido == (int)tipo &&
             lerInteiroArquivo(arquivo, &total) && total >= 0 && total <= CAPACIDADE;

    for(int i = 0; valido && i < total; i++){
        switch(tipo){
            case ARQUIVO_LIVROS: valido = lerLivroArquivo(arquivo, biblioteca); break;
            case ARQUIVO_USUARIOS: valido = lerUsuarioArquivo(arquivo, biblioteca); break;
            case ARQUIVO_EMPRESTIMOS: valido = lerEmprestimoArquivo(arquivo, biblioteca); break;
            default: valido = 0;
        }
    }
    valido = valido && lerLinha(arquivo, linha, sizeof linha) == 1 && strcmp(linha, "FIM") == 0 &&
             !feof(arquivo) && fgetc(arquivo) == EOF && !ferror(arquivo);

    if(fclose(arquivo) != 0 || !valido){
        return -1;
    }
    return 1;
}

// Le os tres arquivos juntos. So aceita o conjunto inteiro da mesma geracao.
int carregarConjunto(struct Biblioteca *biblioteca, int backup, int temporario,
                     int *geracao, int cabecalhos[]){
    int encontrados = 0;
    int valido = 1;
    inicializarBiblioteca(biblioteca);
    *geracao = 0;
    for(int i = 0; i < TOTAL_ARQUIVOS; i++){
        char nome[40];
        int versao = 0;
        snprintf(nome, sizeof nome, "%s%s", nomeArquivo(i, backup), temporario ? ".tmp" : "");
        int resultado = carregarArquivo(nome, i, biblioteca, &versao);
        if(cabecalhos != NULL){
            cabecalhos[i] = versao;
        }
        if(resultado != 0){
            encontrados++;
        }
        if(i == 0){
            *geracao = versao;
        }
        if(resultado != 1 || versao != *geracao){
            valido = 0;
        }
    }
    if(encontrados == 0){
        return 0;
    }
    if(!valido || !conferirVinculos(biblioteca)){
        inicializarBiblioteca(biblioteca);
        *geracao = 0;
        return -1;
    }
    return 1;
}

int carregarBiblioteca(struct Biblioteca *biblioteca, int *geracaoSessao){
    struct Biblioteca copia;
    int geracaoPrincipal, geracaoBackup;
    int principal = carregarConjunto(biblioteca, 0, 0, &geracaoPrincipal, NULL);
    int backup = carregarConjunto(&copia, 1, 0, &geracaoBackup, NULL);

    if(backup == 1 && (principal != 1 || geracaoBackup > geracaoPrincipal)){
        *biblioteca = copia;
        *geracaoSessao = geracaoBackup;
        puts("Dados recuperados do backup automatico.");
        return 1;
    }
    if(principal == 1){
        *geracaoSessao = geracaoPrincipal;
        puts("Dados carregados dos arquivos principais.");
        return 1;
    }
    if(principal == 0 && backup == 0){
        *geracaoSessao = 0;
        puts("Nenhum arquivo de dados encontrado. Acervo vazio.");
        return 1;
    }
    puts("Erro: arquivos ausentes, invalidos ou inacessiveis e nenhum backup completo. Os arquivos foram preservados.");
    return 0;
}

int gravarRegistros(FILE *arquivo, enum TipoArquivo tipo, const struct Biblioteca *biblioteca, int geracao){
    int total;
    switch(tipo){
        case ARQUIVO_LIVROS: total = biblioteca->totalLivros; break;
        case ARQUIVO_USUARIOS: total = biblioteca->totalUsuarios; break;
        case ARQUIVO_EMPRESTIMOS: total = biblioteca->totalEmprestimos; break;
        default: return 0;
    }
    if(fprintf(arquivo, "BIBLIOTECA 1\n%d\n%d\n%d\n", geracao, (int)tipo, total) < 0){
        return 0;
    }
    for(int i = 0; i < total; i++){
        int escrito;
        if(tipo == ARQUIVO_LIVROS){
            const struct Livro *livro = &biblioteca->livros[i];
            escrito = fprintf(arquivo, "%d\n%s\n%s\n%s\n%d\n%d\n%d\n",
                              livro->codigo, livro->titulo, livro->autor, livro->editora,
                              livro->ano, livro->num_exemplares, livro->status);
        }else if(tipo == ARQUIVO_USUARIOS){
            const struct Usuario *usuario = &biblioteca->usuarios[i];
            escrito = fprintf(arquivo, "%d\n%s\n%s\n%s\n%d\n%d\n%d\n",
                              usuario->matricula, usuario->nome, usuario->curso, usuario->telefone,
                              usuario->dataCadastro.dia, usuario->dataCadastro.mes, usuario->dataCadastro.ano);
        }else{
            const struct Emprestimo *emprestimo = &biblioteca->emprestimos[i];
            struct Data data = emprestimo->dataEmprestimo;
            struct Data prazo = emprestimo->dataPrevistaDevolucao;
            escrito = fprintf(arquivo, "%d\n%d\n%d\n%d\n%d\n%d\n%d\n%d\n%d\n%d\n",
                              emprestimo->emp_codigo, emprestimo->matriculaUsuario, emprestimo->codigoLivro,
                              data.dia, data.mes, data.ano, prazo.dia, prazo.mes, prazo.ano, emprestimo->status);
        }
        if(escrito < 0){
            return 0;
        }
    }
    return fputs("FIM\n", arquivo) != EOF;
}

// Alguns ambientes nao substituem um arquivo existente com rename.
// Nesses casos remove o destino legivel antes de renomear, com o outro conjunto preservado.
int promoverArquivo(const char *temporario, const char *destino){
    if(rename(temporario, destino) == 0){
        return 1;
    }
    FILE *arquivo = fopen(destino, "rb");
    if(arquivo == NULL){
        return 0;
    }
    fgetc(arquivo);
    int legivel = !ferror(arquivo);
    if(fclose(arquivo) != 0 || !legivel){
        return 0;
    }
    return remove(destino) == 0 && rename(temporario, destino) == 0;
}

// Grava e valida os tres temporarios antes de trocar qualquer arquivo do conjunto.
int gravarConjunto(const struct Biblioteca *biblioteca, int backup, int geracao){
    char temporario[40];
    for(int i = 0; i < TOTAL_ARQUIVOS; i++){
        const char *nome = nomeArquivo(i, backup);
        snprintf(temporario, sizeof temporario, "%s.tmp", nome);
        FILE *arquivo = fopen(temporario, "wb");
        if(arquivo == NULL){
            printf("Erro ao abrir %s para gravacao.\n", temporario);
            return 0;
        }
        int gravado = gravarRegistros(arquivo, i, biblioteca, geracao);
        if(fclose(arquivo) != 0 || !gravado){
            printf("Erro ao gravar %s.\n", temporario);
            return 0;
        }
    }

    struct Biblioteca conferida;
    int geracaoConferida;
    if(carregarConjunto(&conferida, backup, 1, &geracaoConferida, NULL) != 1 ||
       geracaoConferida != geracao){
        puts("Erro na verificacao dos arquivos temporarios.");
        return 0;
    }
    for(int i = 0; i < TOTAL_ARQUIVOS; i++){
        const char *nome = nomeArquivo(i, backup);
        snprintf(temporario, sizeof temporario, "%s.tmp", nome);
        if(!promoverArquivo(temporario, nome)){
            printf("Erro ao substituir %s.\n", nome);
            return 0;
        }
    }
    return 1;
}

// A geracao avanca a partir de um conjunto valido. Nao reutiliza um numero
// presente em arquivos parciais, para que registros de duas gravacoes nao se misturem.
int proximaGeracao(int atual, const int cabecalhos[], int total){
    while(atual < INT_MAX){
        atual++;
        int i;
        for(i = 0; i < total; i++){
            if(cabecalhos[i] == atual){
                break;
            }
        }
        if(i == total){
            return atual;
        }
    }
    return 0;
}

// Mantem um conjunto valido durante a troca. No primeiro salvamento, grava o backup primeiro.
int salvarComBloqueio(const struct Biblioteca *biblioteca, int *geracaoSessao){
    struct Biblioteca anterior;
    struct Biblioteca copia;
    int geracaoPrincipal, geracaoBackup;
    int cabecalhos[2 * TOTAL_ARQUIVOS];
    int principal = carregarConjunto(&anterior, 0, 0, &geracaoPrincipal, cabecalhos);
    int backup = carregarConjunto(&copia, 1, 0, &geracaoBackup, cabecalhos + TOTAL_ARQUIVOS);
    int geracaoAtual = geracaoPrincipal;
    if(geracaoBackup > geracaoAtual){
        geracaoAtual = geracaoBackup;
    }

    if(geracaoAtual != *geracaoSessao){
        puts("Conflito de salvamento: os arquivos mudaram depois que esta sessao leu ou salvou os dados.");
        puts("Dados da sessao nao salvos. Os arquivos existentes foram preservados.");
        return 0;
    }
    if(principal != 1 && backup != 1 && (principal != 0 || backup != 0)){
        puts("Erro: nao e seguro sobrescrever os arquivos. Dados da sessao nao salvos.");
        return 0;
    }

    int novaGeracao = proximaGeracao(geracaoAtual, cabecalhos, 2 * TOTAL_ARQUIVOS);
    if(novaGeracao == 0){
        puts("Erro: limite de geracoes atingido. Dados da sessao nao salvos.");
        return 0;
    }
    if(principal == 0 && backup == 0){
        if(!gravarConjunto(biblioteca, 1, novaGeracao)){
            puts("Erro: dados da sessao nao salvos.");
            return 0;
        }
        *geracaoSessao = novaGeracao;
        if(!gravarConjunto(biblioteca, 0, novaGeracao)){
            puts("Aviso: dados guardados somente no backup.");
            return 1;
        }
    }else{
        if(principal == 1 && geracaoBackup < geracaoPrincipal){
            if(!gravarConjunto(&anterior, 1, geracaoPrincipal)){
                puts("Erro: nao foi possivel proteger a versao anterior. Dados da sessao nao salvos.");
                return 0;
            }
        }
        if(!gravarConjunto(biblioteca, 0, novaGeracao)){
            puts("Erro: dados da sessao nao salvos. A ultima copia valida foi preservada.");
            return 0;
        }
        *geracaoSessao = novaGeracao;
        if(!gravarConjunto(biblioteca, 1, novaGeracao)){
            puts("Aviso: dados salvos nos arquivos principais, mas o backup nao foi atualizado.");
            return 1;
        }
    }
    puts("Dados salvos e backup automatico atualizado.");
    return 1;
}

int salvarBiblioteca(const struct Biblioteca *biblioteca, int *geracaoSessao){
    const char *bloqueio = "biblioteca.salvamento.lock";

    // A criacao exclusiva da pasta protege a verificacao e a gravacao juntas.
#ifdef _WIN32
    int criado = _mkdir(bloqueio);
#else
    int criado = mkdir(bloqueio, 0700);
#endif
    if(criado != 0){
        puts("Erro: nao foi possivel reservar o salvamento. Outra sessao pode estar gravando.");
        puts("Dados da sessao nao salvos. Os arquivos existentes foram preservados.");
        return 0;
    }

    int salvo = salvarComBloqueio(biblioteca, geracaoSessao);
#ifdef _WIN32
    int removido = _rmdir(bloqueio);
#else
    int removido = rmdir(bloqueio);
#endif
    if(removido != 0){
        puts("Aviso: nao foi possivel remover a pasta biblioteca.salvamento.lock.");
    }
    return salvo;
}

void relatorioLivrosMaisEmprestados(const struct Biblioteca *biblioteca){
    int contagem[CAPACIDADE] = {0};
    int ordem[CAPACIDADE];
    int total = 0;
    for(int i = 0; i < biblioteca->totalEmprestimos; i++){
        int livro = localizarLivro(biblioteca->livros, biblioteca->totalLivros, biblioteca->emprestimos[i].codigoLivro);
        if(livro >= 0){
            contagem[livro]++;
        }
    }
    for(int i = 0; i < biblioteca->totalLivros; i++){
        if(contagem[i] > 0){
            ordem[total] = i;
            total++;
        }
    }
    if(total == 0){
        puts("Nenhum emprestimo registrado.");
        return;
    }

    // Ordenacao da bolha nos indices, sem mover os livros no vetor original.
    for(int fim = total - 1; fim > 0; fim--){
        for(int j = 0; j < fim; j++){
            int primeiro = ordem[j];
            int segundo = ordem[j + 1];
            if(contagem[primeiro] < contagem[segundo] ||
               (contagem[primeiro] == contagem[segundo] &&
                biblioteca->livros[primeiro].codigo > biblioteca->livros[segundo].codigo)){
                ordem[j] = segundo;
                ordem[j + 1] = primeiro;
            }
        }
    }
    puts("Livros mais emprestados (ativos e devolvidos):");
    for(int i = 0; i < total; i++){
        int indice = ordem[i];
        printf("%d. Livro %d | %s | Emprestimos: %d\n", i + 1, biblioteca->livros[indice].codigo,
               biblioteca->livros[indice].titulo, contagem[indice]);
    }
}

void relatorioUsuariosEmAtraso(const struct Biblioteca *biblioteca){
    struct Data hoje;
    if(!obterDataAtual(&hoje)){
        puts("Erro: nao foi possivel obter a data atual.");
        return;
    }
    printf("Emprestimos em atraso em ");
    mostrarData(hoje);
    puts(":");
    int encontrados = 0;
    long diaAtual = numeroDoDia(hoje);
    for(int i = 0; i < biblioteca->totalEmprestimos; i++){
        const struct Emprestimo *emprestimo = &biblioteca->emprestimos[i];
        if(emprestimo->status == 1 && compararDatas(emprestimo->dataPrevistaDevolucao, hoje) < 0){
            mostrarEmprestimo(biblioteca, emprestimo);
            printf("Dias em atraso: %ld\n", diaAtual - numeroDoDia(emprestimo->dataPrevistaDevolucao));
            encontrados++;
        }
    }
    if(encontrados == 0){
        puts("Nenhum emprestimo em atraso.");
    }
}


int lerOpcaoMenu(int *opcao){
    int resultado;
    do{
        resultado = lerInteiro("Escolha uma opcao: ", opcao);
    }while(resultado == 0);
    return resultado == 1;
}

void menuLivros(struct Biblioteca *biblioteca){
    int opcao;
    do{
        puts("\n=== LIVROS ===\n1 - Cadastrar livro\n2 - Pesquisar por codigo\n3 - Pesquisar por titulo\n"
             "4 - Pesquisar por autor\n5 - Listar livros\n6 - Busca avancada\n0 - Voltar");
        if(!lerOpcaoMenu(&opcao)){
            return;
        }
        switch(opcao){
            case 1:
                cadastrarLivros(biblioteca->livros, &biblioteca->totalLivros);
                break;
            case 2: pesquisarLivroPorCodigo(biblioteca); break;
            case 3: pesquisarLivroPorTitulo(biblioteca); break;
            case 4: pesquisarLivroPorAutor(biblioteca); break;
            case 5: mostrarLivrosFiltrados(biblioteca, "", "", 0); break;
            case 6: buscaAvancada(biblioteca); break;
            case 0: break;
            default: puts("Opcao invalida.");
        }
    }while(opcao != 0);
}

void menuUsuarios(struct Biblioteca *biblioteca){
    int opcao;
    do{
        puts("\n=== USUARIOS ===\n1 - Cadastrar usuario\n2 - Pesquisar por matricula\n"
             "3 - Pesquisar por nome\n4 - Listar usuarios\n0 - Voltar");
        if(!lerOpcaoMenu(&opcao)){
            return;
        }
        switch(opcao){
            case 1:
                cadastrarUsuarios(biblioteca->usuarios, &biblioteca->totalUsuarios);
                break;
            case 2: pesquisarUsuarioPorMatricula(biblioteca); break;
            case 3: pesquisarUsuarioPorNome(biblioteca); break;
            case 4: mostrarUsuariosFiltrados(biblioteca, ""); break;
            case 0: break;
            default: puts("Opcao invalida.");
        }
    }while(opcao != 0);
}

void menuEmprestimos(struct Biblioteca *biblioteca){
    int opcao;
    do{
        puts("\n=== EMPRESTIMOS ===\n1 - Realizar emprestimo\n2 - Realizar devolucao\n"
             "3 - Listar emprestimos ativos\n4 - Renovar emprestimo\n0 - Voltar");
        if(!lerOpcaoMenu(&opcao)){
            return;
        }
        switch(opcao){
            case 1: realizarEmprestimo(biblioteca); break;
            case 2: realizarDevolucao(biblioteca); break;
            case 3: listarEmprestimosAtivos(biblioteca); break;
            case 4: renovarEmprestimo(biblioteca); break;
            case 0: break;
            default: puts("Opcao invalida.");
        }
    }while(opcao != 0);
}

void menuRelatorios(const struct Biblioteca *biblioteca){
    int opcao;
    do{
        puts("\n=== RELATORIOS ===\n1 - Livros mais emprestados\n"
             "2 - Usuarios com emprestimos em atraso\n0 - Voltar");
        if(!lerOpcaoMenu(&opcao)){
            return;
        }
        switch(opcao){
            case 1: relatorioLivrosMaisEmprestados(biblioteca); break;
            case 2: relatorioUsuariosEmAtraso(biblioteca); break;
            case 0: break;
            default: puts("Opcao invalida.");
        }
    }while(opcao != 0);
}

int main(void){
    struct Biblioteca biblioteca;
    int geracaoSessao = 0;
    inicializarBiblioteca(&biblioteca);
    if(!carregarBiblioteca(&biblioteca, &geracaoSessao)){
        return EXIT_FAILURE;
    }

    int opcao = -1;
    do{
        puts("\n=== SISTEMA DE BIBLIOTECA ===\n1 - Gerenciar livros\n2 - Gerenciar usuarios\n"
             "3 - Gerenciar emprestimos\n4 - Relatorios e consultas\n"
             "5 - Salvar dados e realizar backup\n0 - Sair");

        // Recebe a opcao escolhida e encerra com salvamento se a entrada terminar.
        if(!lerOpcaoMenu(&opcao)){

            break;
        }
        switch(opcao){
            case 1: menuLivros(&biblioteca); break;
            case 2: menuUsuarios(&biblioteca); break;
            case 3: menuEmprestimos(&biblioteca); break;
            case 4: menuRelatorios(&biblioteca); break;
            case 5: salvarBiblioteca(&biblioteca, &geracaoSessao); break;
            case 0: break;
            default: puts("Opcao invalida.");
        }
    }while(opcao != 0 && !feof(stdin) && !ferror(stdin));

    if(ferror(stdin)){
        puts("Erro de leitura da entrada.");
    }else if(feof(stdin) && opcao != 0){
        puts("Entrada encerrada.");
    }
    if(!salvarBiblioteca(&biblioteca, &geracaoSessao)){
        return EXIT_FAILURE;
    }
    puts("Encerrando sistema.");
    return EXIT_SUCCESS;
}


