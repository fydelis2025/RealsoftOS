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
RES_DIR     := resources              # ← ✅ Pasta de Recursos
ICONS_DIR   := $(RES_DIR)/icons       # ← ✅ Ícones aqui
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

# ├── Saídas
BOOT_BIN    := $(BUILD_DIR)/boot.bin
KERNEL_ELF  := $(BUILD_DIR)/kernel.elf
KERNEL_BIN  := $(BUILD_DIR)/kernel.bin
OS_IMAGE    := $(BUILD_DIR)/realsoft-os.img

# ├── Flags
NASM_FLAGS  := -f elf64 -I $(INC_DIR)/ -I $(RES_DIR)/ -Wall -g
LD_FLAGS    := -m elf_x86_64 -T $(LINKER_SCRIPT) --nmagic
QEMU_FLAGS  := -m 512M -drive file=$(OS_IMAGE),format=raw,if=floppy,readonly=on

# ├── Lista de ícones a copiar
ICON_FILES  := $(shell find $(ICONS_DIR) -type f 2>/dev/null)

# ├── Alvo padrão
.PHONY: all clean run boot kernel resources help

.DEFAULT_GOAL := all

# ======================================
# REGRAS PRINCIPAIS
# ======================================

all: resources $(OS_IMAGE)
	@echo "✅ Build concluído com sucesso!"
	@echo "📦 Imagem: $(OS_IMAGE)"
	@echo "🎨 Ícones integrados de: $(ICONS_DIR)"

# ├── Copia recursos para o build
resources:
	@mkdir -p $(BUILD_DIR)/resources/icons
	@if [ -d "$(ICONS_DIR)" ]; then \
		cp -r $(ICONS_DIR)/* $(BUILD_DIR)/resources/icons/; \
		echo "✅ Ícones copiados para build"; \
	else \
		echo "⚠️  Pasta de ícones não encontrada — criando..."; \
		mkdir -p $(ICONS_DIR)/{16x16,24x24,32x32,48x48,64x64,128x128,256x256,scalable}/{actions,apps,devices,places,status}; \
		echo "✅ Estrutura de ícones criada em $(ICONS_DIR)"; \
	fi
	@if [ -d "$(RES_DIR)/wallpapers" ]; then \
		mkdir -p $(BUILD_DIR)/resources; \
		cp -r $(RES_DIR)/wallpapers $(BUILD_DIR)/resources/; \
	fi

# ├── Imagem final = Bootloader + Kernel
$(OS_IMAGE): $(BOOT_BIN) $(KERNEL_BIN)
	@mkdir -p $(BUILD_DIR)
	cat $(BOOT_BIN) $(KERNEL_BIN) > $@
	@echo "🔗 Imagem montada: boot + kernel concatenados"

# ├── Bootloader
$(BOOT_BIN): $(BOOT_SRC) $(INC_DIR)/fydelterm.inc
	@mkdir -p $(BUILD_DIR)
	$(NASM) -f bin -I $(INC_DIR)/ -o $@ $(BOOT_SRC)
	@echo "✅ Bootloader compilado"

# ├── Kernel
$(KERNEL_ELF): $(KERNEL_SRCS) $(INC_DIR)/fydelterm.inc $(LINKER_SCRIPT)
	@mkdir -p $(BUILD_DIR)
	@for f in $(SRC_KERNEL)/*.asm; do \
	    base=$$(basename $$f .asm); \
	    echo "🔧 Compilando: $$base.asm"; \
	    $(NASM) $(NASM_FLAGS) -o $(BUILD_DIR)/$$base.o $$f; \
	done
	$(LD) $(LD_FLAGS) -o $@ $(BUILD_DIR)/*.o
	@echo "✅ Kernel ligado com sucesso"

$(KERNEL_BIN): $(KERNEL_ELF)
	$(OBJCOPY) -O binary $< $@
	@echo "✅ Kernel binário gerado"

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
	@echo "🗑️  Build limpo"

help:
	@echo "RealSoft OS — Comandos disponíveis:"
	@echo "  make all       → Compila tudo + copia ícones"
	@echo "  make resources → Apenas copia ícones e papéis de parede"
	@echo "  make boot      → Apenas bootloader"
	@echo "  make kernel    → Apenas kernel"
	@echo "  make run       → Compila + executa"
	@echo "  make clean     → Limpa tudo"