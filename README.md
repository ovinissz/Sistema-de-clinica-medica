# 🏥 Sistema de Clínica Médica

Projeto desenvolvido em linguagem C para o gerenciamento de pacientes e agendamentos de uma clínica médica.

## 📌 Sobre o projeto

O sistema permite cadastrar e gerenciar pacientes, realizar agendamentos de consultas e gerar um arquivo de texto com as informações necessárias para o envio de mensagens SMS.

## ⚙️ Funcionalidades

### 👤 Gerenciamento de pacientes
- Cadastrar pacientes.
- Listar pacientes cadastrados.
- Atualizar dados dos pacientes.
- Excluir pacientes.
- Gerar código automático para cada paciente.

### 📅 Gerenciamento de agendamentos
- Cadastrar agendamentos.
- Validar data e horário.
- Verificar se o paciente está cadastrado.
- Impedir agendamentos duplicados no mesmo dia e horário.
- Identificar consultas do tipo Normal ou Retorno.
- Listar agendamentos com os dados dos pacientes.

### 📩 Geração de arquivo SMS
- Gerar um arquivo de texto (`sms.txt`) com o nome do paciente, a data e o horário da consulta.
- Organizar as informações separadas por hífen.

## 🛠️ Tecnologias utilizadas

- Linguagem C
- Manipulação de arquivos
- Structs
- Funções
- Estruturas de repetição e decisão

## ▶️ Como executar

1. Clone este repositório:

   ```bash
   git clone https://github.com/ovinissz/Sistema-de-clinica-medica.git
   ```

2. Entre na pasta do projeto:

   ```bash
   cd Sistema-de-clinica-medica
   ```

3. Compile o programa com GCC:

   ```bash
   gcc "Clinica medica.c" -o clin
