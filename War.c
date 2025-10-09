#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

/* Criando o struct para cada território */
struct territorio{
    char nome[30];
    char cor[10];
    int tropas;
};

struct jogador{
    char nome[30];
    char cor[10];
    char* missao;
};

/* Função para limpar o buffer de entrada */
void limparbuffer(){
    int c;
    while ((c = getchar()) != '\n' && c != EOF);

}

/* Protótipos das funções */
void atacar(struct territorio *atacante, struct territorio *defensor);
void atribuirMissao(char* destino, char* missoes[], int totalMissoes);
int verificarMissao(char* missao,struct territorio* Territorio, int tamanho, char* corJogador);
void liberarMemoria(struct jogador* Jogador, int totalJogadores);


int main(){
    srand(time(NULL)); /* Inicializa gerador de números aleatórios */
    struct territorio *Territorio;
    struct jogador *Jogador;
    int totalTerritorios = 0, totalJogadores = 0;
    int opcao = 0;
    int i = 0, j = 0,k = 0, a = 0, d = 0;
    /* Declarando vetor de missões */
    char* missoes[] = {
        "Ter posse de 3 territorios",
        "Conquistar Metade do Mapa",
        "Ter mais de 40 tropas",
        "Defender 2 territorios",
        "Ter media de 15 tropas por territorio"
    };
    int totalMissoes = 5;

    /* Cadastro de jogadores com quantidade estipulada pelo usuario */
    printf("----Cadastrando Jogadores----\n\n");
    while(totalJogadores <=1){
        printf("Quantidade de jogadores a serem cadstrados: ");
        scanf("%d", &totalJogadores);
        limparbuffer();
        if (totalJogadores <= 1) {
            printf("\n!!Quantidade invalida!!\n\n");
        }
    }


    for(i=0; i<totalJogadores; i++)
    {
        printf("\n\n--Jogador %d\n\n",i+1);
        printf("Nome do Jogador: ");
        fgets(Jogador[i].nome,30,stdin);
        printf("Cor do Jogador: ");
        fgets(Jogador[i].cor,10,stdin);
        /* Garantindo que os jogadores não pegarão cores iguais */
        for(j=0; j<i;j++){
            if(strcmp(Jogador[i].cor, Jogador[j].cor)== 0){
                k++;
            }else{
                k = k;
            }
        }
        if(k>0){
            printf("\nCor ja escolhida por outro jogador!\n");
            i--;
        }else{
            Jogador[i].missao = (char*) malloc(100 * sizeof(char));
            atribuirMissao(Jogador[i].missao, missoes, totalMissoes);
            printf("\nMissao Jogador %d: %s",i+1,Jogador[i].missao);
            printf("\nJogador cadastrado com sucesso\n\n");
        }
        k=0;
    }
    printf("Todos os jogadores foram cadastrados\n");
    printf("Pressione Enter para continuar\n\n");
    getchar();


    /* Cadastro de territorios com quantidade estipulada pelo usuario */
    printf("----Cadastrando Territorios----\n\n");
    while(totalTerritorios <=1){
        printf("Quantidade de territorios a serem cadastrados: ");
        scanf("%d", &totalTerritorios);
        limparbuffer();
        if (totalTerritorios <= 1) {
            printf("\n!!Quantidade invalida!!\n\n");
        }
    }

    /* Usando malloc para alocação dinâmica */
    Territorio = (struct territorio *) malloc(totalTerritorios * sizeof(struct territorio));

    for(i=0; i<totalTerritorios; i++)
    {
        printf("\n\n--Territorio %d\n\n",i+1);
        printf("Nome do Territorio: ");
        fgets(Territorio[i].nome,30,stdin);
        printf("Numero de tropas no Territorio: ");
        scanf("%d",&Territorio[i].tropas);
        limparbuffer();
        printf("Cor do Territorio: ");
        fgets(Territorio[i].cor,10,stdin);
        /* Garantindo que os territorios tenham uma cor válida */
        for(j=0; j<totalJogadores;j++){
            if(strcmp(Territorio[i].cor, Jogador[j].cor)== 0){
                k++;
            }else{
                k = k;
            }
        }
        if(k==0){
            printf("\nCor nao atribuida a nenhum jogador!\n");
            i--;
        }else{
            printf("\Territorio cadastrado com sucesso\n\n");
            k = 0;
        }
    }
    printf("Todos os territorios foram cadastrados\n");
    printf("Pressione Enter para continuar\n\n");
    getchar();

    /* Utilização do while e switch para mostrar o menu e as opções disponíveis */
    do{
        printf("---- War | Territorios ----\n");
        printf("1 - Visualizar Territorios\n");
        printf("2 - Simular Ataque\n");
        printf("0 - Sair\n");
        printf("Escolha uma opcao: ");

        scanf("%d",&opcao);
        limparbuffer();

        switch (opcao){
            case 1: /* Mostrando todos os territórios */
                if(totalTerritorios == 0){
                    printf("\n\nNenhum Territorio Cadastrado\n\n");
                }
                else{
                    printf("\n\n---- Territorios Cadastrados -----\n\n");
                    for(i=0;i<totalTerritorios;i++){
                        printf("Territorio %d\n",i+1);
                        printf("Nome: %s",Territorio[i].nome);
                        printf("Cor: %s",Territorio[i].cor);
                        printf("Tropas: %d\n\n",Territorio[i].tropas);
                    }
                }
                printf("Pressione Enter para continuar");
                getchar();
                break;

            case 2: /* Simular ataque */
                printf("\n\n---- Simular Ataque -----\n\n");
                for(i=0; i<totalTerritorios; i++)
                {
                    printf("Territorio %d\n",i+1);
                    printf("Nome: %s",Territorio[i].nome);
                    printf("Cor: %s",Territorio[i].cor);
                    printf("Tropas: %d\n\n",Territorio[i].tropas);
                }
                /* Conferindo se o atacante tem número de tropas suficientes (>1) */
                do{
                    printf("Territorio atacante: ");
                    scanf("%d", &a);
                    if(Territorio[a].tropas <= 1){
                        printf("\n Territorio com numero de tropas insuficiente\n");
                        i = 0;
                    }else if(d > totalTerritorios){
                        printf("!!Numero de territorio invalido!!\n\n");
                        i = 0;
                    }else{
                        i = 1;
                    }

                }while(i == 0);

                /* Conferindo se o defensor não é uma opção inválida, é o mesmo território ou mesmo time do atacante */
                i = 0;
                do{
                    printf("Territorio defensor: ");
                    scanf("%d", &d);
                    if(d > totalTerritorios){
                        printf("!!Numero de territorio invalido!!\n\n");
                        i = 0;
                    }else if(d == a){
                        printf("!!O defensor nao pode ser igual ao atacante!!\n\n");
                        i = 0;
                    }else if(strcmp(Territorio[a - 1].cor, Territorio[d - 1].cor) == 0){
                        printf("!!O defensor nao pode ter a mesma cor do atacante!!\n\n");
                        i = 0;
                    }
                    else{
                        i = 1;
                    }
                }while(i == 0);

                atacar(&Territorio[a - 1], &Territorio[d - 1]);
                break;

            case 0: /* Finalizar o código */
                printf("Finalizando...");
                break;

            default: /* Evitar opções fora do escopo */
                printf("\nOpcao invalida!\n\n");
                break;
        }
        /* Verificar se alguma missão foi completada */
        for (i = 0; i < totalJogadores; i++) {
            if (verificarMissao(Jogador[i].missao, Territorio, totalTerritorios, Jogador[i].cor)) {
                printf("\nO jogador %s venceu!\n", Jogador[i].nome);
                liberarMemoria(Jogador, totalJogadores);
                opcao =0;
            }
        }
    }while(opcao != 0);
    free(Territorio);
    liberarMemoria(Jogador, totalJogadores);
}

void atacar(struct territorio *atacante, struct territorio *defensor) {
    /* Gerando números aleatórios de 1 a 6 para ataque e defesa */
    int dadoAtacante = (rand() % 6) + 1;
    int dadoDefensor = (rand() % 6) + 1;

    printf("Dado atacante: %d | Dado defensor: %d\n", dadoAtacante, dadoDefensor);

    if (dadoAtacante > dadoDefensor) {
        printf("**O atacante venceu a batalha!**\n\n");
       /* O atacante conquista o território */
        strcpy(defensor->cor, atacante->cor);
        defensor->tropas = defensor->tropas + (atacante->tropas / 2); /* metade das tropas do atacante */
        atacante->tropas /= 2; /* atacante perde metade também */
    } else {
        printf("**O defensor resistiu ao ataque!**\n\n");
        atacante->tropas--; /* perde uma tropa */
    }
}

void atribuirMissao(char* destino, char* missoes[], int totalMissoes) {
    int indice = rand() % totalMissoes; /* Escolhe aleatoriamente a missao */
    strcpy(destino, missoes[indice]);
}

void liberarMemoria(struct jogador* Jogador, int totalJogadores) {
    int i =0;
    for (i = 0; i < totalJogadores; i++) {
        free(Jogador[i].missao);
    }
}

int verificarMissao(char* missao, struct territorio* Territorio, int tamanho, char* corJogador) {
    int countterritorios = 0, counttropas = 0, i = 0;
    for (i = 0; i < tamanho; i++) {
        if (strcmp(Territorio[i].cor, corJogador) == 0)
            countterritorios++;
    }

    for (i = 0; i < tamanho; i++) {
        if (strcmp(Territorio[i].cor, corJogador) == 0)
            counttropas = counttropas + Territorio[i].tropas;
    }

    if (strstr(missao, "Conquistar Metade do Mapa") && countterritorios >= tamanho/2)
        return 1;

    if (strstr(missao, "Ter posse de 3 territorios") && countterritorios >= 3)
        return 1;

    if (strstr(missao, "Ter mais de 40 tropas") && counttropas >= 40)
        return 1;

    if (strstr(missao, "Ter media de 15 tropas por territorio") && (counttropas/countterritorios) >= 15.0)
        return 1;

    if (strstr(missao, "Conquistar os territorios impar")){
        for (i = 0; i < tamanho; i = i+2) {
            if (strcmp(Territorio[i].cor, corJogador) == 0){
                countterritorios++;
            }else{
                return 0;
            }
            return 1;
        }
    }
    return 0;
}
