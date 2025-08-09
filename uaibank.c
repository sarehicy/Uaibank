#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <locale.h>

typedef struct {
    int id;
    char nome[101];
    int idade;
    double saldo;
}usuario;

/*funcoes utilizadas durante o cadastro*/
void verificarNome(char *tmpNome){
        while (strlen(tmpNome) > 100){ //se o nome tiver mais q 100 caracteres, ele pede pra entrar dnv ate ter menos q 100, ou 100
            char tmp[200]; //variavel tmporaria pra entrar com novo nome
            printf("Erro: o nome do usuario deve conter ate 100 caracteres. Insira novamente: ");
            scanf("%s", tmp);
            strcpy(tmpNome, tmp);} //copia a variavel temporaria dentro da tmpNome. fiz isso pq n da pra ler por cima direto, a tmpNome ja tem coisa dentro e n da pra escrever em cima dela c scanf
}

void verificarIdade(int *tmpIdade){
    while (*tmpIdade <= 0){
        printf("Erro: idade invalida. Insira novamente: ");
        scanf("%d", tmpIdade);}
}

void verificarSaldoCad(double *tmpSaldo){
    while (*tmpSaldo < 0){
        printf("Erro: saldo invalido. Insira novamente: ");
        scanf("%lf", tmpSaldo);}
}

void verificarAlocacao(usuario *ponteiro){
    if(ponteiro == NULL){
        printf("Erro: nao foi possivel alocar memoria");
        free(ponteiro);
        exit(1);
    }
}


/*funcao que exibe menu*/
int menu(){
    int operacao;

    printf("       ---- MENU ----    \n");
    printf("|0 - Sair                   |\n");
    printf("|1 - Inserir novo usuario   |\n");
    printf("|2 - Inserir varios usuarios|\n");
    printf("|3 - Buscar usuario         |\n");
    printf("|4 - Transferencia          |\n");
    printf("|5 - Remocao de usuario     |\n");
    printf("\nDigite sua opcao: ");
    scanf("%s", &operacao);

    return operacao;
}


//Funcao para que tudo do .txt vá para o vetor usuarios[] (mais facil de manipular)
void carregarUsuarios(FILE *txt, usuario **usuarios, int *totalUsuarios){
                                        //^^ eh ponteiro de ponteiro pq preciso realocar essa memoria, se for so ponteiro n funfa


    int i = 0; //i vai percorrer a array de usuarios
    while(fscanf(txt,"%d,%[^,],%d,%lf\n", &(*usuarios + i )->id, (*usuarios + i)->nome, &(*usuarios + i)->idade, &(*usuarios + i)->saldo) == 4){
        
        (*totalUsuarios)++; //se conseguiu ler, tem +1 usuario

        /*realocando mais memoria*/
        usuario *tmp = (usuario *) realloc(*usuarios,(*totalUsuarios+1)*sizeof(usuario));
        verificarAlocacao(tmp);
        *usuarios = tmp;


        i++;
    }


}

void funcao_cadastro(FILE *txt, usuario **usuarios, int *totalUsuarios){
    usuario novo;

    printf("Digite os dados do usuário (<nome>, <idade>, <saldo>):\n");
    scanf(" %[^,], %d, %lf", novo.nome, &novo.idade, &novo.saldo);
    
    verificarNome(novo.nome);
    verificarIdade(&novo.idade);
    verificarSaldoCad(&novo.saldo);

    (*totalUsuarios)++;
    novo.id = (*totalUsuarios);

    printf("Usuario inserido com ID %d", novo.id);

    *(*usuarios + ((*totalUsuarios - 1 ))) = novo;

    /*realocando mais memoria*/
        usuario *tmp = (usuario *) realloc(*usuarios,(*totalUsuarios+1)*sizeof(usuario));
        verificarAlocacao(tmp);
        *usuarios = tmp;

    fprintf(txt, "\n%d,%s,%d,%.2lf", novo.id, novo.nome, novo.idade, novo.saldo);

}


int main(){
    /*abrindo arquivo txt*/
    FILE *dadosTxt; // ponteiro para o arquivo txt
    dadosTxt = fopen("uaibank.txt", "a+"); //abrindo txt
                                    //a+ significa que o arquivo será de escrita e leitura

    /*verificando se foi possivel abrir arquivo*/
    if (dadosTxt == NULL){
        printf("\nErro ao abrir arquivo!\n");
        exit(1);
    }



    /*alocando memoria para os usuarios*/
    usuario *usuarios; //criando ponteiro para uma array de usuarios
    usuarios = (usuario *) malloc(sizeof(usuario));  // alocando espaço para UM usuario
                //^^define que eh um ponteiro do tipo struct usuario;
                            // malloc aloca um bloco de memoria do tamanho da struct usuario e retorna o endereco de memoria do bloco
    verificarAlocacao(usuarios); //verifica se foi possivel alocar memoria
    int totalUsuarios = 0;

    /*colocando usuarios que estao no txt dentro da array dos usuarios*/
    carregarUsuarios(dadosTxt, &usuarios, &totalUsuarios);
    funcao_cadastro(dadosTxt, &usuarios, &totalUsuarios);


    /*iniciando programa
    printf("      >>> UAIBANK <<<\n\n");
    int operacao;
    do{
        operacao = menu();

        

    }while (operacao !=0);*/


    free(usuarios);
    return 0;
}

