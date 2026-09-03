# ======================================
# RealSoft OS · Sistema de Build Unificado
# Bootloader + Kernel + Recursos (Ícones/Wallpapers)
# ======================================

# ├── Ferramentas
NASM        := nasm
LD          := ld
OBJCOPY     := objcopy
QEMU        := qemu-system-x86_64

# ├── Diretórios
SRC_CORE    := core
SRC_BOOT    := $(SRC_CORE)/boot
SRC_KERNEL  := $(SRC_CORE)/kernel
INC_DIR     := $(SRC_CORE)/inc
RES_DIR     := resources
ICONS_DIR   := $(RES_DIR)/icons
BUILD_DIR   := build
LINKER_SCRIPT := $(SRC_BOOT)/linker.ld

# ├── Arquivos de origem
BOOT_SRC    := $(SRC_BOOT)/bootloader.asm
KERNEL_SRCS := $(SRC_KERNEL)/kernel.asm     \
               $(SRC_KERNEL)/video.asm      \
               $(SRC_KERNEL)/keyboard.asm   \
               $(SRC_KERNEL)/buffer.asm    \
               $(SRC_KERNEL)/commands.asm   \
               $(SRC_KERNEL)/rede.asm      \
               $(SRC_KERNEL)/audio.asm

# ├── Dependências comuns
COMMON_DEPS := $(INC_DIR)/fydelterm.inc

# ├── Saídas
BOOT_BIN    := $(BUILD_DIR)/boot.bin
KERNEL_ELF  := $(BUILD_DIR)/kernel.elf
KERNEL_BIN  := $(BUILD_DIR)/kernel.bin
OS_IMAGE    := $(BUILD_DIR)/realsoft-os.img

# ├── Flags
NASM_ELF_FLAGS  := -f elf64 -I $(INC_DIR)/ -I $(RES_DIR)/ -Wall -g
NASM_BIN_FLAGS  := -f bin -I $(INC_DIR)/ -I $(RES_DIR)/ -Wall
LD_FLAGS        := -m elf_x86_64 -T $(LINKER_SCRIPT) --nmagic
QEMU_FLAGS      := -m 512M -drive file=$(OS_IMAGE),format=raw,if=floppy,readonly=on

# ├── Lista de ícones a copiar (se existirem)
ICON_FILES  := $(wildcard $(ICONS_DIR)/*)

# ├── Alvo padrão
.PHONY: all clean run boot kernel resources help
.DEFAULT_GOAL := all

# ======================================
# REGRAS PRINCIPAIS
# ======================================

all: resources $(OS_IMAGE)
	@echo ""
	@echo "✅ Build concluído com sucesso!"
	@echo "📦 Imagem: $(OS_IMAGE)"
	@if [ -n "$(ICON_FILES)" ]; then \
		echo "🎨 Ícones copiados: $(words $(ICON_FILES)) arquivos"; \
	fi

# ├── Copia recursos para o build
resources:
	@mkdir -p $(BUILD_DIR)/resources/icons
	@if [ -d "$(ICONS_DIR)" ]; then \
		cp -r $(ICONS_DIR)/* $(BUILD_DIR)/resources/icons/; \
		echo "✅ Ícones copiados para build/resources/icons"; \
	else \
		echo "⚠️  Pasta de ícones não encontrada — criando estrutura padrão..."; \
		mkdir -p $(ICONS_DIR)/{16x16,24x24,32x32,48x48,64x64,128x128,256x256,scalable}/{actions,apps,devices,places,status}; \
		echo "✅ Estrutura de ícones criada em $(ICONS_DIR)"; \
	fi
	@if [ -d "$(RES_DIR)/wallpapers" ]; then \
		mkdir -p $(BUILD_DIR)/resources; \
		cp -r $(RES_DIR)/wallpapers $(BUILD_DIR)/resources/; \
		echo "✅ Papéis de parede copiados"; \
	fi

# ├── Imagem final = Bootloader + Kernel
$(OS_IMAGE): $(BOOT_BIN) $(KERNEL_BIN)
	@mkdir -p $(BUILD_DIR)
	cat $(BOOT_BIN) $(KERNEL_BIN) > $@
	@echo "🔗 Imagem montada: boot + kernel concatenados → $@"

# ├── Bootloader (compila para binário direto)
$(BOOT_BIN): $(BOOT_SRC) $(COMMON_DEPS)
	@mkdir -p $(BUILD_DIR)
	$(NASM) $(NASM_BIN_FLAGS) -o $@ $(BOOT_SRC)
	@echo "✅ Bootloader compilado → $@"

# ├── Kernel (compila objetos → liga → converte para binário)
$(KERNEL_ELF): $(KERNEL_SRCS) $(COMMON_DEPS) $(LINKER_SCRIPT)
	@mkdir -p $(BUILD_DIR)
	@$(foreach f,$(KERNEL_SRCS), \
		base=$$(basename $(f) .asm); \
		echo "🔧 Compilando: $${base}.asm"; \
		$(NASM) $(NASM_ELF_FLAGS) -o $(BUILD_DIR)/$${base}.o $(f) || exit 1; \
	)
	$(LD) $(LD_FLAGS) -o $@ $(BUILD_DIR)/*.o
	@echo "✅ Kernel ligado → $@"

$(KERNEL_BIN): $(KERNEL_ELF)
	$(OBJCOPY) -O binary $< $@
	@echo "✅ Kernel binário gerado → $@"

# ======================================
# ALVOS CONVENIENTES
# ======================================

boot: $(BOOT_BIN)
	@echo "✅ Bootloader pronto"

kernel: $(KERNEL_BIN)
	@echo "✅ Kernel completo pronto"

run: resources $(OS_IMAGE)
	@echo "🚀 Iniciando RealSoft OS no QEMU..."
	$(QEMU) $(QEMU_FLAGS)

clean:
	rm -rf $(BUILD_DIR)
	@echo "🗑️  Diretório de build limpo"

help:
	@echo "======================================"
	@echo "  RealSoft OS — Sistema de Build"
	@echo "======================================"
	@echo "Comandos disponíveis:"
	@echo "  make all       → Compila tudo + copia recursos"
	@echo "  make resources → Apenas copia ícones e papéis de parede"
	@echo "  make boot      → Compila apenas o bootloader"
	@echo "  make kernel    → Compila apenas o kernel"
	@echo "  make run       → Build completo + executa no QEMU"
	@echo "  make clean     → Remove todos os arquivos de build"
	@echo "  make help      → Exibe esta ajuda"