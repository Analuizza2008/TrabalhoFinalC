# Sistema de Notas de Alunos

Sistema de linha de comando em **C** para gerenciar notas de alunos, desenvolvido como Projeto Final da disciplina de Lógica de Programação (UCB, Engenharia de Software).

## Funcionalidades

| Opção | Operação | Descrição |
|:-----:|----------|-----------|
| 1 | Cadastrar | Cadastra um ou mais alunos (nome, disciplina e nota). O código é gerado automaticamente |
| 2 | Listar | Exibe todos os registros |
| 3 | Buscar | Busca por código ou por nome |
| 4 | Alterar | Edita nome, disciplina e nota de um registro, buscando pelo código |
| 5 | Excluir | Remove um registro após confirmação `Tem certeza? S/N` e renumera os códigos |
| 6 | Gerar relatório | Gera `relatorio.txt` e exibe o mesmo conteúdo na tela |
| 7 | Sair | Encerra o programa |

**Disciplinas disponíveis:** Português, Matemática, Artes e Ciências.

## Relatório

Para cada disciplina, o relatório informa a **maior nota**, a **menor nota** e a **média**, além do **total de registros**. Disciplinas sem alunos aparecem como "Sem registros!".

## Armazenamento

Os dados ficam em `registros.txt`, um registro por linha, com campos separados por `;`:

```
codigo;nome;disciplina;nota
1;Ana Souza;1;8.50
```

- Ao iniciar, o programa carrega o arquivo; se ele não existir, avisa e começa vazio.
- Cadastros são gravados no arquivo na hora.

## Como executar

```bash
gcc main.c -o notas
./notas
```

No Windows, execute `notas.exe`.

## Autores

- Matheus Vieira Rocha
- Ana Luíza Rosa de Aguiar
- Leticia Nunes Coutinho
- Luis Eduardo Lima de Oliveira
- Lucas Costa Mota da Silva
