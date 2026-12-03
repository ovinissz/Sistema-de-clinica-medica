#include <stdio.h>
#include <string.h>
#define ARQUIVO "pacientes.dat"
#define ARQUIVO2 "agendamento.dat"
#define ARQ_TEMPO "temp.dat"
#define ARQ_SMS "sms.txt"
typedef struct{
char nome[30];
char convenio[30];
int telefone;
int celular;
}Pacientes;
typedef struct{
    char data[11];
    char hora[6];
    int codigo_paciente;
    char consulta[30];
}agendamento;
Pacientes pacientes;
int proximo_codigo = 1;
int total_pacientes = 0;
int dias_no_mes(int mes, int ano);
int normalizar_data_hora(char *data,char *hora);
int hora_em_minutos(char *hora);
int verificar_paciente(int codigo);
int verificar_horario(char data[], char hora[]);
void cadastrar_paciente();
void listar_pacientes();
void atualizar_paciente();
void excluir_paciente();
void cadastrar_agendamento(); 
void listar_agendamentos();
void arquivos();
void carregar_codigo();
void gerar_arquivo_sms();
void arquivos(){
Pacientes pacientes;
    FILE *arquivo = fopen(ARQUIVO, "r");
    if(arquivo == NULL){
        printf("Erro ao criar o arquivo.\n",arquivo);
        return;
        fclose(arquivo);
}
}
int verificar_paciente(int codigo) {
    Pacientes p;
    int codigo_lido;

    FILE *arquivo = fopen(ARQUIVO, "r");

    if(arquivo == NULL) {
        return 0;
    }

    while(fscanf(arquivo, "%d;%29[^;];%29[^;];%d;%d",
        &codigo_lido, p.nome, p.convenio,
        &p.telefone, &p.celular) == 5) {

        if(codigo_lido == codigo) {
            fclose(arquivo);
            return 1;
        }
    }

    fclose(arquivo);
    return 0;
}
void carregar_codigo(){
            Pacientes pacientes;
            int codigo;
    FILE *arquivo = fopen(ARQUIVO, "r");
    if(arquivo == NULL){
        proximo_codigo = 1;
        printf("Erro ao abrir o arquivo.\n");
        return;
    }
    while(fscanf(arquivo, "%d;%[^;];%[^;];%d;%d\n", &codigo, pacientes.nome, pacientes.convenio, &pacientes.telefone, &pacientes.celular)==5){
    
    if(codigo >= proximo_codigo){
        proximo_codigo = codigo + 1;
    }
}
    fclose(arquivo);
}
void cadastrar_paciente(){
    FILE *arquivo = fopen(ARQUIVO, "a");
    if(arquivo == NULL){
        printf("Erro ao abrir o arquivo.\n");
        return;
    }
    printf("Digite o nome do paciente: ");
    scanf(" %[^\n]s", pacientes.nome);
    printf("Digite o convênio do paciente: ");
    scanf(" %[^\n]s", pacientes.convenio);
    printf("Digite o telefone do paciente: ");
    scanf("%d", &pacientes.telefone);
    printf("Digite o celular do paciente: ");
    scanf("%d", &pacientes.celular);;
    fprintf(arquivo, "%d;%s;%s;%d;%d\n", proximo_codigo, pacientes.nome, pacientes.convenio, pacientes.telefone, pacientes.celular);
    fclose(arquivo);
    printf("Paciente cadastrado com sucesso!\n");
    printf("Total de pacientes cadastrados: %d\n", total_pacientes);
    printf("Código do paciente: %d\n", proximo_codigo);
      proximo_codigo++;
    total_pacientes++;
}
void listar_pacientes(){
    Pacientes pacientes;
    int total = 0;
    int achou = 0;
    FILE *arquivo = fopen(ARQUIVO, "r");
    if(arquivo == NULL){
        printf("Erro ao abrir o arquivo.\n");
        return;
    }
    while(fscanf(arquivo, "%d;%[^;];%[^;];%d;%d\n", &proximo_codigo, pacientes.nome, pacientes.convenio, &pacientes.telefone, &pacientes.celular)==5){
        printf("Código: %d\n", proximo_codigo);
        printf("Nome: %s\n", pacientes.nome);
        printf("Convênio: %s\n", pacientes.convenio);
        printf("Telefone: %d\n", pacientes.telefone);
        printf("Celular: %d\n", pacientes.celular);
        printf("------------------------\n");
        total++;
    }
    fclose(arquivo);
printf("Total de pacientes: %d\n", total);
}
void atualizar_paciente(){
    Pacientes pacientes;
    int achou = 0;
    int codigo;
    int encontrado = 0;
    int codigo_lido;
    FILE *arquivo = fopen(ARQUIVO, "r");
    FILE *arquivo_temp = fopen(ARQ_TEMPO, "w");
    if(arquivo == NULL || arquivo_temp == NULL){
        printf("Erro ao abrir o arquivo.\n");
        return;
    }
    printf("Digite o código do paciente que deseja atualizar: ");
    scanf("%d", &codigo);
    while(fscanf(arquivo, "%d;%[^;];%[^;];%d;%d\n", &codigo_lido, pacientes.nome, pacientes.convenio, &pacientes.telefone, &pacientes.celular)==5){
        if(codigo_lido == codigo){
            encontrado = 1;
            printf("Digite o novo nome do paciente: ");
            scanf(" %[^\n]s", pacientes.nome);
            printf("Digite o novo convênio do paciente: ");
            scanf(" %[^\n]s", pacientes.convenio);
            printf("Digite o novo telefone do paciente: ");
            scanf("%d", &pacientes.telefone);
            printf("Digite o novo celular do paciente: ");
            scanf("%d", &pacientes.celular);
        }
    
        fprintf(arquivo_temp, "%d;%s;%s;%d;%d\n", codigo_lido, pacientes.nome, pacientes.convenio, pacientes.telefone, pacientes.celular);
    }
    fclose(arquivo);
    fclose(arquivo_temp);
    if(encontrado){
        printf("Paciente atualizado com sucesso!\n");
        remove (ARQUIVO);
        rename(ARQ_TEMPO, ARQUIVO);}
        if(!encontrado){
            printf("Paciente não encontrado.\n");
            remove(ARQ_TEMPO);
        }
    }
       void excluir_paciente(){
    Pacientes pacientes;
    int encontrado = 0;
    int codigo_buscado;
    int codigo_lido;

    FILE *arquivo = fopen(ARQUIVO, "r");

    if(arquivo == NULL){
        printf("Erro ao abrir o arquivo.\n");
        return;
    }

    FILE *arquivo_temp = fopen(ARQ_TEMPO, "w");

    if(arquivo_temp == NULL){
        printf("Erro ao abrir o arquivo temporario.\n");
        fclose(arquivo);
        return;
    }

    printf("Digite o código do paciente que deseja excluir: ");
    scanf("%d", &codigo_buscado);

    while(fscanf(arquivo, "%d;%29[^;];%29[^;];%d;%d",
        &codigo_lido, pacientes.nome, pacientes.convenio,
        &pacientes.telefone, &pacientes.celular) == 5){

        if(codigo_lido == codigo_buscado){
            encontrado = 1;
            continue;
        }

        fprintf(arquivo_temp, "%d;%s;%s;%d;%d\n",
            codigo_lido, pacientes.nome, pacientes.convenio,
            pacientes.telefone, pacientes.celular);
    }

    fclose(arquivo);
    fclose(arquivo_temp);

    if(encontrado){
        remove(ARQUIVO);
        rename(ARQ_TEMPO, ARQUIVO);
        printf("Paciente excluído com sucesso!\n");
    }
    else{
        remove(ARQ_TEMPO);
        printf("Paciente não encontrado.\n");
    }
}
        int dias_no_mes(int mes, int ano) {
	int dias[] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
	if (mes == 2 && ((ano % 4 == 0 && ano % 100 != 0) || ano % 400 == 0)) {
		return 29;
	}
	return dias[mes - 1];
}
int normalizar_data_hora(char *data, char *hora) {
	int d, m, a, h, min;
	if (sscanf(data, "%d/%d/%d", &d, &m, &a) != 3) return 0;
	if (sscanf(hora, "%d:%d", &h, &min) != 2) return 0;
	if (a < 2000 || a > 2100) return 0;
	if (m < 1 || m > 12) return 0;
	if (d < 1 || d > dias_no_mes(m, a)) return 0;
	if (h < 0 || h > 23 || min < 0 || min > 59) return 0;
	sprintf(data, "%02d/%02d/%04d", d, m, a);
	sprintf(hora, "%02d:%02d", h, min);
	return 1;
}
int hora_em_minutos(char *hora) {
	int h = 0, m = 0;
	sscanf(hora, "%d:%d", &h, &m);
	return h * 60 + m;
}

int verificar_horario(char data[], char hora[]) {
    agendamento ag;

    FILE *arquivo = fopen(ARQUIVO2, "r");

    if(arquivo == NULL) {
        return 0;
    }

    while(fscanf(arquivo, "%10[^;];%5[^;];%d;%29[^\n]",
        ag.data, ag.hora, &ag.codigo_paciente, ag.consulta) == 4) {

        if(strcmp(ag.data, data) == 0 &&
           strcmp(ag.hora, hora) == 0) {

            fclose(arquivo);
            return 1;
        }
    }

    fclose(arquivo);
    return 0;
}

void cadastrar_agendamento() {
    agendamento ag;
    printf("Digite a data do agendamento (dd/mm/aaaa): ");
    scanf("%s", ag.data);
    printf("Digite a hora do agendamento (hh:mm): ");
    scanf("%s", ag.hora);
    if(!normalizar_data_hora(ag.data, ag.hora)) {
    printf("Data ou hora inválida. Agendamento não cadastrado.\n");
    return;
}
    printf("Digite o código do paciente: ");
    scanf("%d", &ag.codigo_paciente);
    if(verificar_paciente(ag.codigo_paciente) == 0) {
    printf("Paciente não cadastrado!\n");
    return;
    }
    if(verificar_horario(ag.data, ag.hora) == 1) {
    printf("Já existe um agendamento nessa data e horário!\n");
    return;
}
    printf("Digite a consulta (Normal ou Retorno): ");
scanf(" %29[^\n]", ag.consulta);

if(strcmp(ag.consulta, "Normal") != 0 &&
   strcmp(ag.consulta, "Retorno") != 0) {

    printf("Tipo de consulta inválido!\n");
    return;
}
    FILE *arquivo = fopen(ARQUIVO2, "a");

if(arquivo == NULL) {
    printf("Erro ao abrir o arquivo.\n");
    return;
}
    fprintf(arquivo, "%s;%s;%d;%s\n", ag.data, ag.hora, ag.codigo_paciente, ag.consulta);
    fclose(arquivo);
    printf("Agendamento concluido!\n");
}

void listar_agendamentos(){
    agendamento ag;
    Pacientes p;
    int total = 0;
    int codigo_lido;
    int encontrou;

    FILE *arquivo = fopen(ARQUIVO2, "r");

    if(arquivo == NULL){
        printf("Erro ao abrir o arquivo de agendamentos.\n");
        return;
    }

    while(fscanf(arquivo, " %10[^;];%5[^;];%d;%29[^\n]",
        ag.data, ag.hora, &ag.codigo_paciente, ag.consulta) == 4){

        FILE *arquivo_pacientes = fopen(ARQUIVO, "r");

        if(arquivo_pacientes == NULL){
            printf("Erro ao abrir o arquivo de pacientes.\n");
            fclose(arquivo);
            return;
        }

        encontrou = 0;

        while(fscanf(arquivo_pacientes, "%d;%29[^;];%29[^;];%d;%d",
            &codigo_lido, p.nome, p.convenio,
            &p.telefone, &p.celular) == 5){

            if(codigo_lido == ag.codigo_paciente){
                encontrou = 1;
                break;
            }
        }

        fclose(arquivo_pacientes);

        if(encontrou){
            printf("Paciente: %s\n", p.nome);
        }
        else{
            printf("Paciente não encontrado.\n");
        }

        printf("Data: %s\n", ag.data);
        printf("Hora: %s\n", ag.hora);
        printf("Código: %d\n", ag.codigo_paciente);
        printf("Consulta: %s\n", ag.consulta);
        printf("------------------------\n");

        total++;
    }

    fclose(arquivo);

    printf("Total de agendamentos: %d\n", total);
}

void gerar_arquivo_sms(){
    agendamento ag;
    Pacientes p;
    int codigo_lido;
    int encontrou;
    int total = 0;

    FILE *arquivo = fopen(ARQUIVO2, "r");

    if(arquivo == NULL){
        printf("Erro ao abrir os agendamentos.\n");
        return;
    }

    FILE *arquivo_sms = fopen(ARQ_SMS, "w");

    if(arquivo_sms == NULL){
        printf("Erro ao criar arquivo SMS.\n");
        fclose(arquivo);
        return;
    }

    while(fscanf(arquivo, " %10[^;];%5[^;];%d;%29[^\n]",
        ag.data, ag.hora, &ag.codigo_paciente, ag.consulta) == 4){

        FILE *arquivo_pacientes = fopen(ARQUIVO, "r");

        if(arquivo_pacientes == NULL){
            printf("Erro ao abrir pacientes.\n");
            fclose(arquivo);
            fclose(arquivo_sms);
            return;
        }

        encontrou = 0;

        while(fscanf(arquivo_pacientes,
            " %d;%29[^;];%29[^;];%d;%d",
            &codigo_lido, p.nome, p.convenio,
            &p.telefone, &p.celular) == 5){

            if(codigo_lido == ag.codigo_paciente){
                encontrou = 1;
                break;
            }
        }

        fclose(arquivo_pacientes);

        if(encontrou){
            fprintf(arquivo_sms, "%s-%s-%s\n",
                p.nome, ag.data, ag.hora);
            total++;
        }
    }

    fclose(arquivo);
    fclose(arquivo_sms);

    printf("Arquivo SMS gerado com sucesso!\n");
    printf("Total de mensagens: %d\n", total);
}

   
int main(){

    carregar_codigo();

    int opcao;
    int opcao_paciente;
    int opcao_agendamento;

    do {

        printf("\n");
        printf("====================================\n");
        printf("       SISTEMA DE CLINICA MEDICA    \n");
        printf("====================================\n");
        printf("             MENU PRINCIPAL         \n");
        printf("------------------------------------\n");
        printf("  1 - Gerenciar pacientes\n");
        printf("  2 - Gerenciar agendamentos\n");
        printf("  0 - Sair do sistema\n");
        printf("------------------------------------\n");
        printf("  Escolha uma opcao: ");
        scanf("%d", &opcao);

        switch(opcao){

            case 1:

                printf("\n");
                printf("====================================\n");
                printf("          MENU DE PACIENTES         \n");
                printf("====================================\n");
                printf("  1 - Cadastrar paciente\n");
                printf("  2 - Listar pacientes\n");
                printf("  3 - Atualizar paciente\n");
                printf("  4 - Excluir paciente\n");
                printf("  0 - Voltar ao menu principal\n");
                printf("------------------------------------\n");
                printf("  Escolha uma opcao: ");
                scanf("%d", &opcao_paciente);

                switch(opcao_paciente){

                    case 1:
                        cadastrar_paciente();
                        break;

                    case 2:
                        listar_pacientes();
                        break;

                    case 3:
                        atualizar_paciente();
                        break;

                    case 4:
                        excluir_paciente();
                        break;

                    case 0:
                        printf("Voltando ao menu principal...\n");
                        break;

                    default:
                        printf("Opcao invalida!\n");
                }

                break;

            case 2:

                printf("\n");
                printf("====================================\n");
                printf("        MENU DE AGENDAMENTOS        \n");
                printf("====================================\n");
                printf("  1 - Cadastrar agendamento\n");
                printf("  2 - Listar agendamentos\n");
                printf("  3 - Gerar arquivo para SMS\n");
                printf("  0 - Voltar ao menu principal\n");
                printf("------------------------------------\n");
                printf("  Escolha uma opcao: ");
                scanf("%d", &opcao_agendamento);

                switch(opcao_agendamento){

                    case 1:
                        cadastrar_agendamento();
                        break;

                    case 2:
                        listar_agendamentos();
                        break;

                    case 3:
                        gerar_arquivo_sms();
                        break;

                    case 0:
                        printf("Voltando ao menu principal...\n");
                        break;

                    default:
                        printf("Opcao invalida!\n");
                }

                break;

            case 0:

                printf("\n");
                printf("====================================\n");
                printf("   Obrigado por utilizar o sistema! \n");
                printf("====================================\n");
                break;

            default:
                printf("Opcao invalida! Tente novamente.\n");
        }

    } while(opcao != 0);

    return 0;
}