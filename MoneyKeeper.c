#include <stdio.h>
#include <string.h>

int opcao = -1;
float saldo, despesa, receita;
int total = 0;
//Struct necessario para organizar os itens
typedef struct {
    int id;
    char nome[50];
    float valor;
    char data[11];
    char tipo[11];
} Transacao;

//Limitante de total de transacoes
Transacao transacoes[100];

#define MAX_TRANSACOES 100
//historico de transacoes
Transacao historico[MAX_TRANSACOES];
int totalTransacoes = 0;

//listando as transações
void listarTransacoes()
    {
        if (total == 0)
        {
            printf("Total de zero transações na lista");
        } 
        
        else 
        {
            for (int i = 0; i < total; i++)
            {

                printf("\n");
                printf("\n======================================================\n");
                printf("id: %d\n", transacoes[i].id);
                printf("nome: %s\n", transacoes[i].nome);
                printf("valor: %.2f\n", transacoes[i].valor);
                printf("data: %s\n", transacoes[i].data);
                printf("tipo: %s\n",transacoes[i].tipo);
                printf("\n======================================================\n");
                printf("\n");
            }
            

        }
        
    }


//sistema geral de salvamento
void saveData()
{
    FILE *arquivo = fopen("MoneyKeeper.dat", "wb");
    if (arquivo == NULL)
    {
        printf("ERROR, FILE DO NOT OPEN\n");
        return;
    }
     // Grava o contador
    fwrite(&total, sizeof(total), 1, arquivo);

    // Grava todas as transações
    fwrite(transacoes, sizeof(Transacao), total, arquivo);

    // Fecha o arquivo
    fclose(arquivo);

}
//sistema geral pra LOAD. 
void loadData()
{
    FILE *arquivo = fopen("MoneyKeeper.dat", "rb");
    if (arquivo == NULL)
    {
        return;
    }
    if (fread(&total, sizeof(total), 1, arquivo) != 1)
{
    total = 0;
    fclose(arquivo);
    return;
}
    if (total < 0 || total > MAX_TRANSACOES)
{
    total = 0;
    fclose(arquivo);
    return;
}
    if (fread(transacoes, sizeof(Transacao), total, arquivo) != total)
{
    total = 0;
    fclose(arquivo);
    return;
}

    fclose(arquivo);
    
}







int main()
{
    loadData();

    char confirmar;

    while (opcao != 0) 
    {

        printf ( "Selecione uma das opções abaixo \n 1 - Registrar receita \n 2 - Registrar despesa \n 3 - Consultar saldo \n 4 - Listar Transacoes \n 0 - Sair \n");
        
        if (scanf("%d", &opcao) != 1)
        {
            printf("Invalido.\n");

            while (getchar() != '\n');

            opcao = -1;
        }

        else
        {
             if (opcao == 1 || opcao == 2)
            {
                printf("Deseja continuar? (S/N): ");
                scanf(" %c", &confirmar);

                if (confirmar == 'N' || confirmar == 'n')
                {
                    continue;
                }
            }

            switch (opcao) 
            {
                case 1:
                    transacoes[total].id = total + 1;

                    printf("Digite o nome da receita: ");
                    scanf(" %49[^\n]", transacoes[total].nome);

                    printf("Digite o valor da receita: ");
                    scanf("%f", &transacoes[total].valor);

                    printf("Digite a data (DD/MM/AAAA): ");
                    scanf(" %10s", transacoes[total].data);

                    strcpy(transacoes[total].tipo, "receita");

                    total++;

                    break;
                case 2:
                    transacoes[total].id = total + 1;

                    printf("Digite o nome da despesa: ");
                    scanf(" %49[^\n]", transacoes[total].nome);

                    printf("Digite o valor da despesa: ");
                    scanf("%f", &transacoes[total].valor);

                    printf("Digite a data (DD/MM/AAAA): ");
                    scanf(" %10s", transacoes[total].data);

                    strcpy(transacoes[total].tipo, "despesa");

                    total++;

                    break;
                
                case 3:
                    saldo = 0;

                    for (int i = 0 ; i < total; i++)
                    {
                        if (strcmp(transacoes[i].tipo, "receita") == 0)
                        {
                            saldo += transacoes[i].valor;
                        }
                        else
                        {
                            saldo -= transacoes[i].valor;
                        }
                    }

                    printf("consultar saldo.\n");
                    printf("Seu saldo é: R$ %.2f\n", saldo);
                    break;
                    
                case 4:
                    listarTransacoes();
                    break;
                case 0:
                    saveData();
                    printf("Saindo do programa\n");
                    break;

                default:
                    printf("numero invalido!\n");
                    break;
            }

        }
      

    }
    
    return 0;
    
}