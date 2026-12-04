BUILD    ?= build
PTLCTF   ?= infrastructure/ptlctf

BIN_PATH      := $(CURDIR)/$(BUILD)/ptl/server:$(CURDIR)/$(BUILD)/ptl/student

.DEFAULT_GOAL := help
.PHONY: compile setup run register clean help

setup:
	@test -f $(BUILD)/build.ninja || meson setup $(BUILD)

compile: setup
	meson compile -C $(BUILD)

run: compile
	@test -n "$(idx)" || { echo "Usage: make run idx=<challenge>  (ex: make run idx=3)"; exit 1; }
	@PATH="$(BIN_PATH):$${PATH}" $(PTLCTF) run $(idx)

register:
	@test -n "$(email)" || { echo "Usage: make register email=<adresse>  (ex: make register email=moi@bull.com)"; exit 1; }
	@$(PTLCTF) register $(email)

clean:
	rm -rf $(BUILD)

help:
	@echo "Cibles :"
	@echo "  make setup                configure le build dir une seule fois (skip si déjà fait)"
	@echo "  make compile              meson compile (setup automatique si besoin)"
	@echo "  make run idx=<0..10>      compile puis lance le challenge via infrastructure/ptlctf"
	@echo "  make register email=...   enregistre l'email dans infrastructure/cfg"
	@echo "  make clean                supprime le build dir"
