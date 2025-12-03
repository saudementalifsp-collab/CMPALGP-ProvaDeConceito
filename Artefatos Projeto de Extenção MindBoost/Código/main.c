#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <locale.h>
#include <string.h>
#include <time.h>

#define NUM_MAX_CAD 1024


typedef struct Pessoa
{
    int ocupado;
    int posto;
    int pensamento;
    int ambiente;
    char como[1024];
    char reflexao[1024];
} Pessoa;


Pessoa vetor_pessoas[NUM_MAX_CAD];
int total_pessoas = 0;
char caminho_arquivo_pessoas[1024];


void cadastro_inicializar();
int cadastro_verificar_capacidade_maxima();
void cadastro_inserir_pessoa(Pessoa pessoa);
void cadastro_inicializar_arquivo();
void cadastro_carregar_dados_arquivo();
void cadastro_salvar_dados_arquivo();
int tela_menu_opcoes();
void tela_iniciar();
void tela_relatorio();
int tela_sair();
int tela_mensagem(char *mensagem);
int leia_posto();
int leia_pensamento();
int leia_ambiente();
void leia_como(char *str);
void leia_reflexao(char *str);
void limpar_buffer();


const char* obter_posto_string(int posto) {
    switch (posto) {
        case 1: return "Recruta";
        case 2: return "Soldado Antigo";
        case 3: return "Cabo";
        case 4: return "3º Sargento";
        case 5: return "2º Sargento";
        case 6: return "1º Sargento";
        case 7: return "Subtenente";
        case 8: return "2º Tenente";
        case 9: return "1º Tenente";
        case 10: return "Capitão";
        case 11: return "Major";
        default: return "Não Identificado";
    }
}

const char* obter_ambiente_string(int ambiente) {
    switch (ambiente) {
        case 1: return "Trabalho";
        case 2: return "Faculdade";
        case 3: return "Casa (Mora sozinho(a))";
        case 4: return "Casa (Mora com familiares/amigos)";
        default: return "Não Identificado";
    }
}


int main()
{
    setlocale(LC_ALL, "portuguese");
    srand(time(NULL));
    system("chcp 1252>nul");

    int sair = 0;
    int opcao;

    cadastro_inicializar();
    cadastro_inicializar_arquivo();
    cadastro_carregar_dados_arquivo();

    do
    {
        opcao = tela_menu_opcoes();

        switch(opcao)
        {
        case 1:
            tela_iniciar();
            break;
        case 2:
            tela_relatorio();
            break;
        case 3:
            sair = tela_sair();
            break;
        default:
            printf("\nOpção Inválida! Pressione Enter para tentar novamente...");
            system("pause>nul");
        }

    }
    while(sair == 0);

    cadastro_salvar_dados_arquivo();

    system("cls");
    printf("\nFim da execução do programa!\n");

    return 0;
}


void limpar_buffer()
{
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}


int tela_menu_opcoes()
{
    int opcao;

    system("cls");
    printf("Menu de Opções \n");
    printf("1 - Iniciar \n");
    printf("2 - Relatório \n");
    printf("3 - Sair \n\n");

    printf("Escolha uma opção: ");

    int erro = scanf("%d", &opcao);
    limpar_buffer();
    if(erro != 1)
    {
        opcao = -1;
    }

    return opcao;
}


void tela_iniciar()
{
    int continuar = 0;
    Pessoa pessoa;

    do
    {
        system("cls");
        printf("1 - Iniciar Novo Cadastro \n");

        if(cadastro_verificar_capacidade_maxima())
        {
            printf("\nErro: Capacidade máxima de cadastros (%d) atingida!\n", NUM_MAX_CAD);
            system("pause>nul");
            break;
        }


        pessoa.ocupado = 1;


        pessoa.posto = leia_posto();



        pessoa.pensamento = leia_pensamento();


        if (pessoa.pensamento == 2) {
            printf("\nFico feliz que esteja bem. Retornando ao menu principal.\n");
            system("pause>nul");
            continuar = 0;
            break;
        }


        pessoa.ambiente = leia_ambiente();


        limpar_buffer();
        leia_como(pessoa.como);
        leia_reflexao(pessoa.reflexao);


        cadastro_inserir_pessoa(pessoa);

        continuar = tela_mensagem("\nGostaria de iniciar outra execução?");

    }
    while(continuar == 1);
}


void tela_relatorio()
{
    system("cls");
    printf("2 - Relatório de Cadastros \n\n");
    printf("Total de Pessoas Cadastradas: %d\n\n", total_pessoas);


    for(int i = 0; i < NUM_MAX_CAD; i++)
    {
        if(vetor_pessoas[i].ocupado == 1)
        {
            printf("--- Cadastro na Posição %d ---\n", i);

            printf("Posto: %s (%d)\n", obter_posto_string(vetor_pessoas[i].posto), vetor_pessoas[i].posto);
            printf("Pensamento: %s\n", vetor_pessoas[i].pensamento == 1 ? "Sim (Ruim)" : "Não (Feliz)");
            printf("Ambiente: %s (%d)\n", obter_ambiente_string(vetor_pessoas[i].ambiente), vetor_pessoas[i].ambiente);
            printf("Como (EsPCEx pode ajudar): %s\n", vetor_pessoas[i].como);
            printf("Reflexão (Causa dos pensamentos): %s\n", vetor_pessoas[i].reflexao);
            printf("-------------------------------\n\n");
        }
    }

    printf("\nPressione qualquer tecla para voltar ao menu...");
    system("pause>nul");
}

int tela_sair()
{
    system("cls");
    printf("3 - Sair\n");
    return tela_mensagem("\nDeseja mesmo sair?");
}


int tela_mensagem(char *mensagem)
{
    char ch;
    char texto[256] = "";

    strcat(texto, mensagem);
    strcat(texto, " (s/n): ");

    do
    {
        printf("%s", texto);
        scanf(" %c", &ch);
        limpar_buffer();

        ch = toupper(ch);

        if(ch != 'S' && ch != 'N')
        {
            printf("ERRO: Digite 's' ou 'n'!\n");
        }

    }
    while(ch != 'S' && ch != 'N');

    return (ch == 'S') ? 1 : 0;
}


int leia_posto()
{
    int posto, erro;

    do
    {

        printf("\n1-Recruta\n2-Soldado antigo\n3-Cabo\n4-3° Sargento\n5-2° Sargento\n6-1° Sargento\n7-Subtenente\n8-2° Tenente\n9-1° Tenente\n10-Capitão\n11-Major\n\nDigite o número referente ao posto (1-11): ");
        erro = scanf("%d", &posto);
        limpar_buffer();

        if(erro != 1 || posto < 1 || posto > 11)
        {
            printf("ERRO: Digite um valor válido entre 1 e 10!\n");
            erro = -1;
        }

    }
    while(erro != 1);

    return posto;
}

int leia_pensamento()
{
    int pensamento, fe, erro;
    char *versiculos[] =
    {
        "Mateus 11:28-30:\n'Venham a mim, todos os que estão cansados...'",
        "Filipenses 4:6-7:\n'Não andem ansiosos por coisa alguma...'",
        "Salmo 34:18:\n'O Senhor está perto dos que têm o coração quebrantado...'",
        "Isaías 41:10:\n'Não tema, pois estou com você...'",
        "Romanos 12:2:\n'Não se adaptem ao padrão deste mundo...'",
        "Filipenses 4:8:\n'Tudo o que for verdadeiro...'"
    };
    int totalVersiculos = sizeof(versiculos)/sizeof(versiculos[0]);

    do
    {
        printf("\n1-Sim\n2-Não\n\nVocê tem pensamentos ruins?: ");
        erro = scanf("%d", &pensamento);
        limpar_buffer();

        if(erro != 1 || (pensamento != 1 && pensamento != 2))
        {
            printf("ERRO: Digite 1 para sim ou 2 para não!\n");
            erro = 1;
            continue;
        }

        erro = 0;

        if(pensamento == 1)
        {
            printf("\n1-Sim\n2-Não\n\nVocê acredita em Deus?: ");

            if(scanf("%d", &fe) != 1)
            {
                limpar_buffer();
                fe = 2;
            } else {
                limpar_buffer();
            }

            if(fe == 1)
            {
                int idx = rand() % totalVersiculos;
                printf("\n%s\n", versiculos[idx]);

            }
            else
            {
                char *mensagens[] =
                {
                    "Você é mais capaz do que imagina!",
                    "Cada dia é uma nova chance de recomeçar!",
                    "Acredite no seu potencial, você tem muito valor!",
                    "Mesmo passos pequenos te aproximam do objetivo!"
                };

                int total = sizeof(mensagens)/sizeof(mensagens[0]);
                int idx = rand() % total;

                printf("\n%s\n", mensagens[idx]);
            }

            printf("\nSe precisar conversar, ligue 188.\n");
            system("pause>nul");
        }
        else if(pensamento == 2)
        {

            break;
        }

    }
    while(erro == 1);

    return pensamento;
}

int leia_ambiente()
{
    int ambiente, erro;

    do
    {

        printf("\n1-Trabalho\n2-Faculdade\n3-Casa(moro sozinho(a))\n4-Casa(moro com familiares/amigos)\n\nDigite o número referente ao ambiente que pensa ser o responsável principal por esses pensamentos(1-4): ");
        if(scanf("%d", &ambiente) != 1)
        {
            limpar_buffer();
            erro = 1;
            continue;
        }
        limpar_buffer();

        erro = 0;

        if( ambiente < 1 || ambiente > 4)
        {
            printf("ERRO: Digite um valor entre 1 e 4!\n");
            erro = 1;
        }

    }
    while(erro == 1);

    return ambiente;
}

void leia_como(char *str)
{
    int erro;

    do
    {
        printf("\nComo a EsPCEx(Escola Preparatória de Cadetes do Exército) pode me ajudar no momento?: ");
        if(fgets(str, 1024, stdin) == NULL) str[0] = '\0';
        str[strcspn(str, "\n")] = '\0';

        erro = 0;

        if(strlen(str) > 1022)
        {
            printf("ERRO: No máximo 1022 caracteres!\n");
            erro = 1;
        }
        if(strlen(str) < 3)
        {
            printf("ERRO: Deve ter pelo menos 3 caracteres!\n");
            erro = 1;
        }

    }
    while(erro == 1);
}

void leia_reflexao(char *str)
{
    int erro;

    do
    {
        printf("\nPorque será que eu tenho esses pensamentos?: ");
        if(fgets(str, 1024, stdin) == NULL) str[0] = '\0';
        str[strcspn(str, "\n")] = '\0';

        erro = 0;

        if(strlen(str) > 1022)
        {
            printf("ERRO: No máximo 1022 caracteres!\n");
            erro = 1;
        }

    }
    while(erro == 1);
}


void cadastro_inicializar()
{
    total_pessoas = 0;

    for(int i=0; i < NUM_MAX_CAD; i++)
        vetor_pessoas[i].ocupado = 0;
}

int cadastro_verificar_capacidade_maxima()
{
    return (total_pessoas >= NUM_MAX_CAD);
}

void cadastro_inserir_pessoa(Pessoa pessoa)
{

    for(int i = 0; i < NUM_MAX_CAD; i++)
    {
        if(vetor_pessoas[i].ocupado == 0)
        {
            vetor_pessoas[i] = pessoa;

            total_pessoas++;
            printf("\nCadastro realizado com sucesso na posição %d!\n", i);
            system("pause>nul");
            return;
        }
    }

    printf("\nErro ao inserir: Capacidade máxima atingida!\n");
    system("pause>nul");
}


void cadastro_inicializar_arquivo()
{
    strcpy(caminho_arquivo_pessoas, "cadastro.txt");


    FILE *fp = fopen(caminho_arquivo_pessoas, "r");

    if(fp == NULL)
    {
        fp = fopen(caminho_arquivo_pessoas, "w");
        if (fp != NULL) {
            fprintf(fp, "%d\n", total_pessoas);
            fclose(fp);
        } else {
             printf("Erro fatal: Não foi possível criar o arquivo de cadastro!\n");
             exit(EXIT_FAILURE);
        }
    }
    else fclose(fp);
}

void cadastro_carregar_dados_arquivo()
{
    FILE *fp = fopen(caminho_arquivo_pessoas, "r");

    if(fp == NULL)
    {

        return;
    }

    char temp_buffer[1024];
    int pessoas_lidas = 0;

    if (fgets(temp_buffer, sizeof(temp_buffer), fp) == NULL || sscanf(temp_buffer, "%d", &total_pessoas) != 1) {
         fclose(fp);
         return;
    }


    for(int i = 0; pessoas_lidas < total_pessoas && i < NUM_MAX_CAD; i++)
    {
        Pessoa pessoa;


        if (fgets(temp_buffer, sizeof(temp_buffer), fp) == NULL || sscanf(temp_buffer, "%d", &pessoa.posto) != 1) break;


        if (fgets(temp_buffer, sizeof(temp_buffer), fp) == NULL || sscanf(temp_buffer, "%d", &pessoa.pensamento) != 1) break;


        if (fgets(temp_buffer, sizeof(temp_buffer), fp) == NULL || sscanf(temp_buffer, "%d", &pessoa.ambiente) != 1) break;


        if (fgets(pessoa.reflexao, sizeof(pessoa.reflexao), fp) == NULL) break;
        pessoa.reflexao[strcspn(pessoa.reflexao, "\n")] = '\0';


        if (fgets(pessoa.como, sizeof(pessoa.como), fp) == NULL) break;
        pessoa.como[strcspn(pessoa.como, "\n")] = '\0';


        pessoa.ocupado = 1;
        vetor_pessoas[i] = pessoa;
        pessoas_lidas++;
    }


    total_pessoas = pessoas_lidas;

    fclose(fp);
}

void cadastro_salvar_dados_arquivo()
{
    FILE *fp = fopen(caminho_arquivo_pessoas, "w");

    if(fp == NULL)
    {
        printf("Erro ao salvar o arquivo!\n");
        exit(EXIT_FAILURE);
    }

    fprintf(fp, "%d\n", total_pessoas);


    for(int i = 0; i < NUM_MAX_CAD; i++)
    {
        if(vetor_pessoas[i].ocupado == 1)
        {

            fprintf(fp, "%d\n", vetor_pessoas[i].posto);
            fprintf(fp, "%d\n", vetor_pessoas[i].pensamento);
            fprintf(fp, "%d\n", vetor_pessoas[i].ambiente);
            fprintf(fp, "%s\n", vetor_pessoas[i].reflexao);
            fprintf(fp, "%s\n", vetor_pessoas[i].como);
        }
    }

    fclose(fp);
}
