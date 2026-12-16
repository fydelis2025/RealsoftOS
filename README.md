# RealsoftOS (Projeto Legado / Arquivo de Estudo)

> ⚠️ **Status do Projeto:** Arquivado / Obsoleto.  
> Este repositório representa os primeiros passos, testes de arquitetura e experimentos de baixo nível que serviram como laboratório de aprendizado. O desenvolvimento ativo foi encerrado aqui para dar lugar a uma arquitetura moderna, construída do zero e com nova identidade.

---

## 📌 Sobre o Projeto

O **RealsoftOS** nasceu com o objetivo de explorar na prática os fundamentos da criação de sistemas operacionais: boot, gerenciamento básico de hardware, comunicação direta com a memória de vídeo e estruturação de kernel.

Embora este código não receba mais atualizações ou suporte, ele permanece público como **registro histórico e material de referência** da evolução técnica do projeto.

## 🧠 Principais Aprendizados

Durante o desenvolvimento desta versão, foram explorados e validados conceitos essenciais que pavimentaram a nova geração do sistema:

* **Processo de Boot:** Compreensão prática de bootloaders, transição de modos de operação da CPU e carregamento do kernel.
* **Programação Bare-Metal:** Escrita de rotinas em Assembly e C sem dependência de bibliotecas padrão do sistema hospedeiro.
* **Acesso Direto ao Hardware:** Manipulação de registradores, interrupções e escrita direta em buffer de vídeo (modo texto VGA).
* **Arquitetura e Linkagem:** Uso de scripts de linker customizados para organizar seções de memória (`.text`, `.data`, `.bss`).

## 🚀 Evolução: A Nova Geração

A partir da experiência acumulada no RealsoftOS, todo o conhecimento foi consolidado e reescrito sob uma nova arquitetura, com foco em desempenho, zero dependências externas, suporte aprimorado de boot e recursos avançados.

👉 **Acompanhe a evolução e os novos projetos no perfil:** [github.com/fydelis2025](https://github.com/fydelis2025)

---

## 📄 Licença

Este código é mantido exclusivamente para fins educacionais e de consulta histórica. Sinta-se à vontade para estudar, bifurcar (fork) e utilizar os trechos como referência em seus próprios estudos de sistemas operacionais.
