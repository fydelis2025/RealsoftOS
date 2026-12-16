<div align="center">

# RealsoftOS

### O projeto que ensinou o caminho

[![Status](https://img.shields.io/badge/status-legado%20%2F%20arquivo%20de%20estudo-orange?style=for-the-badge)](#-sobre-o-projeto)
[![Foco](https://img.shields.io/badge/foco-aprendizado%20em%20sistemas%20operacionais-blue?style=for-the-badge)](#-principais-aprendizados)
[![Nova geração](https://img.shields.io/badge/evolução-FydelisTechOS-green?style=for-the-badge)](#-nova-forma-fydelistechos)

> **Este repositório não é um produto final. É um laboratório.**
>
> O RealsoftOS ficou para trás como código ativo, mas cumpriu o papel mais
> importante que um projeto pode cumprir: **ensinar**. Tudo o que foi
> aprendido aqui — boot, kernel, hardware, arquitetura — renasce agora,
> com nova forma e nova identidade, no **FydelisTechOS**.

</div>

---

## 📌 Sobre o projeto

O **RealsoftOS** nasceu da curiosidade de entender, na prática, como um
sistema operacional começa: o que acontece entre ligar a máquina e o
primeiro código rodar, como falar direto com o hardware e como organizar
um kernel sem depender de outro sistema por baixo.

Ele não recebeu as atualizações que um sistema completo exigiria — e está
tudo bem. Projetos de aprendizado não precisam "chegar lá": precisam
**deixar o caminho conhecido**. Este repositório permanece público como
registro dessa jornada e material de estudo para quem está começando no
mesmo ponto.

| | |
| :--- | :--- |
| **Estado** | Legado — sem desenvolvimento ativo |
| **Papel** | Laboratório e arquivo de estudo |
| **Sucessor** | FydelisTechOS (nova arquitetura, nova identidade) |
| **Uso recomendado** | Ler, estudar, bifurcar e experimentar |

## 🧠 Principais aprendizados

| Área | O que o RealsoftOS ensinou |
| :--- | :--- |
| **Boot** | Como o bootloader entrega o controle ao kernel e por que os primeiros bytes importam |
| **Bare-metal** | Programar em C e Assembly sem biblioteca padrão, sem sistema hospedeiro |
| **Hardware direto** | Registradores, interrupções e escrita direta na memória de vídeo (VGA) |
| **Linkagem** | Scripts de linker organizando `.text`, `.rodata`, `.data` e `.bss` na memória |
| **Arquitetura** | Separar núcleo, interface e configuração desde o começo do projeto |
| **Persistência** | Errar, travar, depurar e continuar — a habilidade que sustenta todas as outras |

> A lição maior não foi técnica: foi perceber que sistema operacional
> não é magia. É código, memória e decisões — e dá para aprender
> construindo um, peça por peça.

## 🗂️ Estrutura do repositório

```text
RealsoftOS/
├── core/        # núcleo do sistema
├── dashboard/   # painel / interface de acompanhamento
├── desktop/     # ambiente de área de trabalho
├── pam.d/       # configuração de autenticação (PAM)
├── ui/          # interface do usuário
├── config.json  # configuração do projeto
└── Makefile     # automação de compilação
```

<details>
<summary><strong>Como explorar este código</strong></summary>

1. Comece pelo `Makefile` para entender como o projeto é compilado.
2. Siga para `core/` — é onde mora a lógica central do sistema.
3. Veja `ui/`, `desktop/` e `dashboard/` para a parte de interface.
4. Consulte `config.json` e `pam.d/` para configuração e autenticação.

O código é mantido como foi escrito na época, de propósito: ele mostra
o aprendizado acontecendo, não uma versão maquiada dele.

</details>

## 🚀 Nova forma: FydelisTechOS

O RealsoftOS não morreu — **mudou de forma**.

Com a experiência acumulada aqui, o projeto foi repensado do zero como
**FydelisTechOS**: nova arquitetura, identidade própria e um ecossistema
que hoje inclui artigos técnicos, laboratórios práticos, lives de
bootloader e até uma linguagem de programação própria, a **Neuralese**,
pensada para comunicação entre IAs.

| RealsoftOS (ontem) | FydelisTechOS (hoje) |
| :--- | :--- |
| Experimento de aprendizado | Projeto em evolução ativa |
| Primeiros testes de boot e kernel | Bootloader próprio demonstrado ao vivo |
| Código como estudo pessoal | Artigos, laboratórios e comunidade |
| Pergunta: "consigo fazer um SO?" | Pergunta: "o que mais dá para construir?" |

👉 **Acompanhe a evolução:** [fydelistech.com.br](https://fydelistech.com.br) ·
[github.com/fydelis2025](https://github.com/fydelis2025)

## 🤝 Para quem está começando

Se você chegou aqui estudando sistemas operacionais: bem-vindo. Leia o
código, quebre, conserte, faça seu fork. Foi exatamente assim que este
projeto cumpriu seu papel — e é assim que o próximo capítulo está sendo
escrito.

## 📄 Licença e uso

Código mantido para fins educacionais e de consulta histórica. Sinta-se
à vontade para estudar, bifurcar (fork) e usar trechos como referência
nos seus próprios estudos de sistemas operacionais, com os devidos créditos.

---

<div align="center">

**RealsoftOS** — onde o aprendizado começou ·
**FydelisTechOS** — onde ele continua

*Vivendo e aprendendo, um commit de cada vez.*

</div>
