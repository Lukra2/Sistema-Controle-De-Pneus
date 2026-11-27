#include <stdio.h>  // Biblioteca para entrada e saida de dados
#include <string.h> // Biblioteca utilizada para comparar textos (login e senha)

// Definimos o tamanho maximo da matriz.
// Ela comporta ate 3 eixos, com 4 posicoes de pneus em cada um.
#define LINHAS 3
#define COLUNAS 4

// Criamos uma estrutura para guardar todas as informacoes do veiculo.
// Assim conseguimos trabalhar com o tipo, a quantidade de eixos
// e os numeros dos pneus dentro de uma unica variavel.
typedef struct
{
    int tipoVeiculo;
    int lin;
    int col;
    int pneus[LINHAS][COLUNAS];
} Veiculo;

// PROTOTIPOS DAS FUNCOES
// Aqui declaramos as funcoes que serao utilizadas no programa.
// Isso permite que o main reconheca essas funcoes antes de suas definicoes.
int login();
void escolherVeiculo(Veiculo *v);
int posicaoValida(Veiculo v, int i, int j);
int verificarNumRepetido(Veiculo v, int numero);
int contarPneus(Veiculo v);
int quantidadeEsperada(Veiculo v);
const char *nomeEixo(Veiculo v, int i);
const char *nomePosicao(Veiculo v, int i, int j);
void cadastrarPneus(Veiculo *v);
void mostrarPneus(Veiculo v);
void realizarRodizio(Veiculo *v);
void mostrarLegenda(Veiculo v);
int solicitarPosicao(Veiculo v, int *linha, int *coluna,
                     const char *ordem);

// PROGRAMA PRINCIPAL
int main()
{

    Veiculo veiculo;
    int opcao;

    // Antes de acessar o sistema, o usuario precisa realizar o login.
    // Caso os dados estejam incorretos, o programa sera encerrado.
    if (!login())
    {
        printf("\nAcesso negado! Verifique seu usuario e senha.\n");
        return 0;
    }

    printf("\nLogin realizado com sucesso!\n");

    // Depois do login, solicitamos qual veiculo sera utilizado.
    escolherVeiculo(&veiculo);

    // O menu continua aparecendo enquanto o usuario nao escolher sair.
    do
    {

        printf("\n====================================\n");
        printf("       SISTEMA CONTROLE DE PNEUS\n");
        printf("====================================\n");

        printf("Veiculo selecionado: ");

        // Mostramos o nome do veiculo que foi escolhido anteriormente.
        if (veiculo.tipoVeiculo == 1)
            printf("Truck\n");
        else if (veiculo.tipoVeiculo == 2)
            printf("Toco\n");
        else
            printf("Carreta 3 Eixos\n");

        // Tambem mostramos a quantidade esperada e a quantidade cadastrada.
        printf("Pneus esperados: %d\n", quantidadeEsperada(veiculo));
        printf("Pneus cadastrados: %d\n", contarPneus(veiculo));

        printf("------------------------------------\n");
        printf("1 - Cadastrar Pneus\n");
        printf("2 - Mostrar Disposicao dos Pneus\n");
        printf("3 - Realizar Rodizio\n");
        printf("4 - Mostrar Legenda dos Eixos\n");
        printf("0 - Sair\n");
        printf("------------------------------------\n");

        printf("Escolha uma opcao: ");
        scanf("%d", &opcao);

        // O switch direciona o usuario para a funcao correspondente
        // a opcao escolhida no menu.
        switch (opcao)
        {

        case 1:
            cadastrarPneus(&veiculo);
            break;

        case 2:
            mostrarPneus(veiculo);
            break;

        case 3:
            realizarRodizio(&veiculo);
            break;

        case 4:
            mostrarLegenda(veiculo);
            break;

        case 0:
            printf("\nEncerrando sistema...\n");
            printf("Obrigado por utilizar o sistema!\n");
            break;

        default:
            // Caso seja digitada uma opcao que nao existe no menu.
            printf("\nOpcao invalida! Tente novamente.\n");
        }

    } while (opcao != 0);

    return 0;
}

// FUNCAO DE LOGIN
int login()
{

    char usuario[20];
    char senha[20];

    printf("====================================\n");
    printf("       SISTEMA CONTROLE DE PNEUS\n");
    printf("====================================\n");

    // Recebemos o usuario e a senha digitados na tela.
    printf("Digite seu usuario: ");
    scanf("%19s", usuario);

    printf("Digite sua senha: ");
    scanf("%19s", senha);

    // Comparamos os dados informados com o login e a senha definidos.
    // O strcmp retorna zero quando os textos sao iguais.
    if (strcmp(usuario, "uniavan") == 0 &&
        strcmp(senha, "123") == 0)
    {

        return 1; // Dados corretos: permite entrar no sistema.
    }

    return 0; // Dados incorretos: impede o acesso.
}

// ESCOLHER O TIPO DE VEICULO
void escolherVeiculo(Veiculo *v)
{

    int opcao;
    int i, j;

    printf("\n====================================\n");
    printf("         SELECAO DE VEICULO\n");
    printf("====================================\n");

    printf("1 - Truck (10 pneus / 3 eixos)\n");
    printf("2 - Toco (6 pneus / 2 eixos)\n");
    printf("3 - Carreta 3 Eixos (12 pneus)\n");

    printf("\nSelecione o veiculo: ");
    scanf("%d", &opcao);

    // De acordo com a escolha, definimos quantas linhas e colunas
    // serao utilizadas para representar os pneus na matriz.
    switch (opcao)
    {

    case 1:
        v->tipoVeiculo = 1;
        v->lin = 3;
        v->col = 4;
        break;

    case 2:
        v->tipoVeiculo = 2;
        v->lin = 2;
        v->col = 4;
        break;

    case 3:
        v->tipoVeiculo = 3;
        v->lin = 3;
        v->col = 4;
        break;

    default:
        // Se a opcao nao existir, utilizamos o Truck como padrao.
        printf("\nOpcao invalida! Truck selecionado como padrao.\n");

        v->tipoVeiculo = 1;
        v->lin = 3;
        v->col = 4;
    }

    // Antes de comecar o cadastro, colocamos zero em todas as posicoes.
    // Assim sabemos quais lugares ainda nao possuem pneus cadastrados.
    for (i = 0; i < LINHAS; i++)
    {

        for (j = 0; j < COLUNAS; j++)
        {

            v->pneus[i][j] = 0;
        }
    }

    printf("\nVeiculo selecionado com sucesso!\n");
    printf("Quantidade de pneus: %d\n", quantidadeEsperada(*v));
}

// IDENTIFICAR O NOME DE CADA EIXO
const char *nomeEixo(Veiculo v, int i)
{

    // No Truck temos um eixo dianteiro e dois eixos traseiros.
    if (v.tipoVeiculo == 1)
    {

        if (i == 0)
            return "Eixo dianteiro";

        if (i == 1)
            return "Primeiro eixo traseiro";

        return "Segundo eixo traseiro";
    }

    // No Toco temos um eixo dianteiro e um traseiro.
    if (v.tipoVeiculo == 2)
    {

        if (i == 0)
            return "Eixo dianteiro";

        return "Eixo traseiro";
    }

    // Na carreta, identificamos os tres eixos do semirreboque.
    if (i == 0)
        return "Primeiro eixo do semirreboque";

    if (i == 1)
        return "Segundo eixo do semirreboque";

    return "Terceiro eixo do semirreboque";
}

// IDENTIFICAR A POSICAO DE CADA PNEU
const char *nomePosicao(Veiculo v, int i, int j)
{

    // No eixo dianteiro do Truck e do Toco existem apenas
    // dois pneus: um do lado esquerdo e outro do lado direito.
    if ((v.tipoVeiculo == 1 || v.tipoVeiculo == 2) && i == 0)
    {

        if (j == 1)
            return "Dianteiro esquerdo";

        if (j == 2)
            return "Dianteiro direito";
    }

    // Nos demais eixos, utilizamos as quatro colunas
    // para identificar os pneus externos e internos.
    switch (j)
    {

    case 0:
        return "Externo esquerdo";

    case 1:
        return "Interno esquerdo";

    case 2:
        return "Interno direito";

    case 3:
        return "Externo direito";
    }

    return "Posicao desconhecida";
}

// VERIFICAR SE A POSICAO DA MATRIZ PODE SER UTILIZADA
int posicaoValida(Veiculo v, int i, int j)
{

    // Primeiro verificamos se a linha e a coluna estao
    // dentro dos limites da matriz do veiculo escolhido.
    if (i < 0 || i >= v.lin ||
        j < 0 || j >= v.col)
    {

        return 0;
    }

    // O Truck e o Toco possuem somente dois pneus no eixo dianteiro.
    // Por isso, as colunas 1 e 4 ficam vazias nessa primeira linha.
    if ((v.tipoVeiculo == 1 || v.tipoVeiculo == 2) && i == 0)
    {

        if (j == 0 || j == 3)
            return 0;
    }

    // Se passou pelas verificacoes, a posicao pode receber um pneu.
    return 1;
}

// VERIFICAR SE O NUMERO DE FOGO JA FOI CADASTRADO
int verificarNumRepetido(Veiculo v, int numero)
{

    int i, j;

    // Percorremos a matriz para procurar se o numero informado
    // ja aparece em alguma outra posicao do veiculo.
    for (i = 0; i < v.lin; i++)
    {

        for (j = 0; j < v.col; j++)
        {

            // Ignoramos os lugares que nao fazem parte da configuracao.
            if (posicaoValida(v, i, j))
            {

                if (v.pneus[i][j] == numero)
                {
                    return 1; // Numero encontrado: ja esta cadastrado.
                }
            }
        }
    }

    return 0; // Numero nao encontrado: pode ser utilizado.
}

// CONTAR QUANTOS PNEUS JA FORAM CADASTRADOS
int contarPneus(Veiculo v)
{

    int i, j;
    int contador = 0;

    // Verificamos cada posicao valida da matriz.
    for (i = 0; i < v.lin; i++)
    {

        for (j = 0; j < v.col; j++)
        {

            // Quando encontramos um numero diferente de zero,
            // significa que existe um pneu cadastrado naquele lugar.
            if (posicaoValida(v, i, j) &&
                v.pneus[i][j] != 0)
            {

                contador++;
            }
        }
    }

    return contador;
}

// DEFINIR A QUANTIDADE DE PNEUS DE CADA VEICULO
int quantidadeEsperada(Veiculo v)
{

    // Cada tipo de veiculo possui uma quantidade diferente de pneus.
    if (v.tipoVeiculo == 1)
        return 10;

    if (v.tipoVeiculo == 2)
        return 6;

    return 12;
}

// CADASTRAR OS NUMEROS DE FOGO DOS PNEUS
void cadastrarPneus(Veiculo *v)
{

    int i, j;
    int num;

    // Antes de iniciar um novo cadastro, limpamos a matriz.
    // Dessa forma, os numeros antigos nao interferem no novo cadastro.
    for (i = 0; i < LINHAS; i++)
    {

        for (j = 0; j < COLUNAS; j++)
        {

            v->pneus[i][j] = 0;
        }
    }

    printf("\n====================================\n");
    printf("           CADASTRO DE PNEUS\n");
    printf("====================================\n");

    // Mostramos o nome do veiculo escolhido.
    printf("Veiculo: %s\n",
           v->tipoVeiculo == 1 ? "Truck" : v->tipoVeiculo == 2 ? "Toco"
                                                               : "Carreta 3 Eixos");

    printf("Total de pneus a cadastrar: %d\n",
           quantidadeEsperada(*v));

    printf("\nInforme o numero de fogo de cada pneu.\n");
    printf("Os numeros devem ser positivos e exclusivos.\n");

    // Percorremos as linhas e colunas para preencher
    // somente as posicoes utilizadas pelo veiculo.
    for (i = 0; i < v->lin; i++)
    {

        printf("\n------------------------------------\n");
        printf("%s\n", nomeEixo(*v, i));
        printf("------------------------------------\n");

        for (j = 0; j < v->col; j++)
        {

            if (posicaoValida(*v, i, j))
            {
                // O do-while faz a pergunta novamente quando
                // o numero informado for invalido ou estiver repetido.
                short erro = 0;
                do
                {
                    erro = 0; // igual a 1 caso ocorra algum erro e tenha que reiniciar
                    printf("%s - Numero de fogo: ",
                    nomePosicao(*v, i, j));

                    // verifica se scan do numero deu errado
                    if (scanf(" %d", &num) != 1) {
                        erro = 1;
                        fgetc(stdin); // retira o caractere incorreto do buffer de entrada
                        printf("ERRO: Insira um numero valido!\n");
                    } 

                    // Nao permitimos numeros iguais ou menores que zero.
                    if (num <= 0 && erro == 0)
                    {
                        erro = 1;
                        printf("ERRO: Informe um numero positivo!\n");
                    }
                    if (verificarNumRepetido(*v, num) && erro == 0)
                    {
                        erro = 1;
                        printf("ERRO: Este numero de fogo ja esta cadastrado!\n");
                    }

                } while (erro == 1);

                // Depois de validar, guardamos o numero na matriz.
                v->pneus[i][j] = num;
            }
        }
    }

    printf("\n====================================\n");
    printf("       CADASTRO CONCLUIDO!\n");
    printf("====================================\n");

    // Ao finalizar, mostramos quantos pneus foram registrados.
    printf("Pneus cadastrados: %d de %d\n",
           contarPneus(*v),
           quantidadeEsperada(*v));
}

// MOSTRAR A DISPOSICAO DOS PNEUS NA MATRIZ
void mostrarPneus(Veiculo v)
{

    int i, j;

    printf("\n====================================\n");
    printf("       DISPOSICAO DOS PNEUS\n");
    printf("====================================\n");

    // Cada linha representa um eixo do veiculo.
    for (i = 0; i < v.lin; i++)
    {

        printf("\n%s\n", nomeEixo(v, i));

        // As colunas representam as posicoes dos pneus naquele eixo.
        for (j = 0; j < v.col; j++)
        {

            if (posicaoValida(v, i, j))
            {

                // Exibimos a identificacao e o numero de fogo do pneu.
                printf("[%s: %d] ",
                       nomePosicao(v, i, j),
                       v.pneus[i][j]);
            }
            else
            {

                // Os espacos que nao sao utilizados aparecem vazios.
                printf("[---] ");
            }
        }

        printf("\n");
    }

    printf("\n------------------------------------\n");

    // Tambem mostramos o total cadastrado em relacao ao esperado.
    printf("Total de pneus cadastrados: %d/%d\n",
           contarPneus(v),
           quantidadeEsperada(v));

    printf("------------------------------------\n");
}

// SOLICITAR A POSICAO DO PNEU QUE SERA TROCADO
int solicitarPosicao(Veiculo v, int *linha, int *coluna,
                     const char *ordem)
{

    int l, c;

    printf("\n====================================\n");
    printf("%s PNEU PARA O RODIZIO\n", ordem);
    printf("====================================\n");

    // O usuario informa a linha e a coluna onde o pneu esta localizado.
    printf("Informe a linha do eixo (1 ate %d): ", v.lin);
    scanf("%d", &l);

    printf("Informe a coluna do pneu (1 ate %d): ", v.col);
    scanf("%d", &c);

    // Na matriz, os indices comecam em zero.
    // Como o usuario informa as posicoes a partir de um,
    // diminuimos um de cada valor para localizar o pneu corretamente.
    l--;
    c--;

    // Verificamos se a posicao escolhida realmente existe no veiculo.
    if (!posicaoValida(v, l, c))
    {

        printf("\nERRO: Esta posicao nao pertence ao veiculo!\n");
        return 0;
    }

    // Tambem verificamos se existe um pneu cadastrado naquele lugar.
    if (v.pneus[l][c] == 0)
    {

        printf("\nERRO: Nao existe pneu cadastrado nesta posicao!\n");
        return 0;
    }

    // Guardamos as coordenadas escolhidas para utilizar no rodizio.
    // Os ponteiros permitem devolver essas informacoes para a funcao
    // que solicitou a posicao.
    *linha = l;
    *coluna = c;

    // Para evitar confusoes, mostramos qual pneu foi selecionado.
    printf("\nPneu selecionado:\n");
    printf("Eixo: %s\n", nomeEixo(v, l));
    printf("Posicao: %s\n", nomePosicao(v, l, c));
    printf("Numero de fogo: %d\n", v.pneus[l][c]);

    return 1; // Posicao encontrada e validada.
}

// REALIZAR A TROCA DE POSICAO ENTRE DOIS PNEUS
void realizarRodizio(Veiculo *v)
{

    int l1, c1;
    int l2, c2;
    int aux;
    int confirmar;

    printf("\n====================================\n");
    printf("          RODIZIO DE PNEUS\n");
    printf("====================================\n");

    // Antes de permitir a troca, verificamos se todos os pneus
    // do veiculo ja foram cadastrados.
    if (contarPneus(*v) != quantidadeEsperada(*v))
    {

        printf("\nATENCAO!\n");
        printf("O cadastro de pneus ainda nao foi concluido.\n");
        printf("Cadastre todos os %d pneus antes do rodizio.\n",
               quantidadeEsperada(*v));

        return;
    }

    printf("\nEscolha as duas posicoes que deseja trocar.\n");
    printf("O sistema identificara o eixo e o lado de cada pneu.\n");

    // Primeiro solicitamos a localizacao do pneu que sera trocado.
    if (!solicitarPosicao(*v, &l1, &c1, "PRIMEIRO"))
    {
        return;
    }

    // Depois fazemos o mesmo para o segundo pneu.
    if (!solicitarPosicao(*v, &l2, &c2, "SEGUNDO"))
    {
        return;
    }

    // Nao faz sentido realizar a troca de um pneu pela mesma posicao.
    if (l1 == l2 && c1 == c2)
    {

        printf("\nERRO: Voce selecionou a mesma posicao duas vezes!\n");
        printf("Escolha dois pneus diferentes para realizar a troca.\n");

        return;
    }

    // Antes de modificar a matriz, apresentamos os dados
    // dos dois pneus para que o usuario possa conferir a operacao.
    printf("\n====================================\n");
    printf("         CONFIRMACAO DO RODIZIO\n");
    printf("====================================\n");

    printf("\nPNEU 1:\n");
    printf("Eixo: %s\n", nomeEixo(*v, l1));
    printf("Posicao: %s\n", nomePosicao(*v, l1, c1));
    printf("Numero de fogo: %d\n", v->pneus[l1][c1]);

    printf("\nPNEU 2:\n");
    printf("Eixo: %s\n", nomeEixo(*v, l2));
    printf("Posicao: %s\n", nomePosicao(*v, l2, c2));
    printf("Numero de fogo: %d\n", v->pneus[l2][c2]);

    printf("\nDeseja confirmar a troca?\n");
    printf("1 - Sim, realizar rodizio\n");
    printf("2 - Nao, cancelar operacao\n");
    printf("Opcao: ");

    scanf("%d", &confirmar);

    // Se o usuario nao confirmar, mantemos tudo como estava.
    if (confirmar != 1)
    {

        printf("\nRodizio cancelado. Nenhuma alteracao foi realizada.\n");
        return;
    }

    // Utilizamos uma variavel auxiliar para guardar temporariamente
    // o primeiro numero enquanto realizamos a troca dos dois pneus.
    aux = v->pneus[l1][c1];

    v->pneus[l1][c1] = v->pneus[l2][c2];

    v->pneus[l2][c2] = aux;

    printf("\n====================================\n");
    printf("       RODIZIO REALIZADO!\n");
    printf("====================================\n");

    // Mostramos onde cada numero de fogo ficou depois da troca.
    printf("O numero de fogo %d agora ocupa:\n",
           v->pneus[l1][c1]);

    printf("%s - %s\n",
           nomeEixo(*v, l1),
           nomePosicao(*v, l1, c1));

    printf("\nO numero de fogo %d agora ocupa:\n",
           v->pneus[l2][c2]);

    printf("%s - %s\n",
           nomeEixo(*v, l2),
           nomePosicao(*v, l2, c2));

    // Por fim, exibimos a matriz atualizada para conferir o resultado.
    printf("\nNova disposicao dos pneus:\n");

    mostrarPneus(*v);
}

// MOSTRAR A LEGENDA DOS EIXOS E DAS POSICOES
void mostrarLegenda(Veiculo v)
{

    printf("\n====================================\n");
    printf("          LEGENDA DOS EIXOS\n");
    printf("====================================\n");

    printf("\nVEICULO SELECIONADO: ");

    // A legenda muda conforme o tipo de veiculo escolhido.
    // Assim o usuario consegue identificar a quantidade e a funcao
    // de cada eixo antes de realizar o cadastro ou o rodizio.

    if (v.tipoVeiculo == 1)
    {

        printf("TRUCK\n");

        printf("\nEIXO 1 - DIANTEIRO\n");
        printf("Possui 2 pneus.\n");
        printf("Um pneu dianteiro esquerdo e um direito.\n");

        printf("\nEIXO 2 - PRIMEIRO TRASEIRO\n");
        printf("Possui 4 pneus, sendo dois de cada lado.\n");

        printf("\nEIXO 3 - SEGUNDO TRASEIRO\n");
        printf("Possui 4 pneus, sendo dois de cada lado.\n");
    }

    else if (v.tipoVeiculo == 2)
    {

        printf("TOCO\n");

        printf("\nEIXO 1 - DIANTEIRO\n");
        printf("Possui 2 pneus, esquerdo e direito.\n");

        printf("\nEIXO 2 - TRASEIRO\n");
        printf("Possui 4 pneus, sendo dois de cada lado.\n");
    }

    else
    {

        printf("CARRETA 3 EIXOS\n");

        printf("\nEIXO 1 DO SEMIRREBOQUE\n");
        printf("Possui 4 pneus, dois de cada lado.\n");

        printf("\nEIXO 2 DO SEMIRREBOQUE\n");
        printf("Possui 4 pneus, dois de cada lado.\n");

        printf("\nEIXO 3 DO SEMIRREBOQUE\n");
        printf("Possui 4 pneus, dois de cada lado.\n");
    }

    // Explicamos como as quatro colunas da matriz representam
    // a posicao de cada pneu nos eixos com quatro pneus.
    printf("\n------------------------------------\n");
    printf("LEGENDA DAS COLUNAS DA MATRIZ\n");
    printf("------------------------------------\n");

    printf("Coluna 1 - Pneu externo esquerdo\n");
    printf("Coluna 2 - Pneu interno esquerdo\n");
    printf("Coluna 3 - Pneu interno direito\n");
    printf("Coluna 4 - Pneu externo direito\n");

    // No Truck e no Toco, o primeiro eixo utiliza somente
    // as duas colunas centrais, pois possui apenas dois pneus.
    if (v.tipoVeiculo == 1 || v.tipoVeiculo == 2)
    {

        printf("\nATENCAO: No eixo dianteiro, apenas as\n");
        printf("colunas 2 e 3 sao utilizadas:\n");
        printf("Coluna 2 - Dianteiro esquerdo\n");
        printf("Coluna 3 - Dianteiro direito\n");
    }

    // Finalizamos mostrando a quantidade de pneus do veiculo
    // e quantos ja foram cadastrados no sistema.
    printf("\n====================================\n");
    printf("TOTAL DE PNEUS: %d\n",
           quantidadeEsperada(v));

    printf("PNEUS CADASTRADOS: %d\n",
           contarPneus(v));

    printf("====================================\n");

    printf("\nConsulte esta legenda para identificar\n");
    printf("corretamente cada posicao durante o rodizio.\n");
}