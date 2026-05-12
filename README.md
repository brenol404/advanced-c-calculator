# 🖩 Calculadora Avançada em C

Uma calculadora de terminal robusta e modular desenvolvida em C, com suporte a operações matemáticas básicas, potenciação, radiciação, leitura de arquivos em lote e log automático de histórico.

## ✨ Funcionalidades
* **Operações Básicas:** Adição (`+`), Subtração (`-`), Multiplicação (`*`) e Divisão (`/`).
* **Operações Avançadas:** Potenciação (`^`) e Raiz Quadrada (`r`).
* **Modo de Arquivo (Lote):** Permite ler um arquivo de texto contendo várias operações e processá-las de uma vez.
* **Log de Histórico:** Salva automaticamente todas as contas realizadas em um arquivo `history.txt`.
* **Interface Colorida:** Feedback visual intuitivo com cores no terminal (erros em vermelho, sucessos em verde).
* **Proteção de I/O:** Tratamento completo contra divisões por zero, raízes negativas, lixo de buffer e EOF (End Of File).

## 🚀 Como Compilar
Você pode usar o Makefile incluso digitando apenas:
```bash
make
```
Ou compilar manualmente com o GCC:
```bash
gcc Calculator.c -o calculator -lm
```

## 💻 Como Usar

### 1. Modo Interativo
Basta rodar o executável e seguir as instruções na tela:
```bash
./calculator
```

### 2. Modo CLI (Linha de Comando com Arquivo)
Você pode passar um arquivo de texto contendo as operações diretamente pela linha de comando.
```bash
./calculator contas.txt
```
**Formato esperado no arquivo `contas.txt`:**
```text
+ 10 5
- 100 45
* 3.5 2
/ 10 0
r 144
^ 2 8
```

## 🛠️ Tecnologias e Conceitos Aplicados
* **Linguagem:** C
* **Conceitos:** Manipulação e leitura segura de Arquivos (`fgets`, `sscanf`), Argumentos de Linha de Comando (`argc`, `argv`), Passagem por Referência e Cores ANSI.