# NPC_DIR := $(abspath $(dir $(lastword $(MAKEFILE_LIST))))
# MAIN := $(NPC_DIR)/csrc/main.cpp
# TOP := $(NPC_DIR)/vsrc/top.v

# all:
# 	@echo "Write this Makefile by your self."

# sim:
# 	$(call git_commit, "sim RTL") # DO NOT REMOVE THIS LINE!!!
# 	verilator --cc --exe --build --trace-fst \
# 		--top-module top \
# 		$(MAIN) $(TOP)

# include ../Makefile

# run: sim
# 	$(NPC_DIR)/obj_dir/Vtop

# wave: run
# 	gtkwave $(NPC_DIR)/waveform.fst

NPC_DIR := $(abspath $(dir $(lastword $(MAKEFILE_LIST))))

MAIN := $(NPC_DIR)/csrc/main.cpp
TOP := $(NPC_DIR)/vsrc/top.v
NXDC := $(NPC_DIR)/constr/top.nxdc
AUTO_BIND := $(NPC_DIR)/build/auto_bind.cpp

.DEFAULT_GOAL := run

include $(NVBOARD_HOME)/scripts/nvboard.mk
include ../Makefile

YSYX_HOME := $(abspath $(NPC_DIR)/..)

$(AUTO_BIND): $(NXDC)
	mkdir -p $(NPC_DIR)/build
	python3 $(NVBOARD_HOME)/scripts/auto_pin_bind.py $< $@

sim: $(AUTO_BIND) $(NVBOARD_ARCHIVE)
	$(call git_commit, "sim RTL") # DO NOT REMOVE THIS LINE!!!
	verilator --cc --exe --build --trace-fst \
		--top-module top \
		-CFLAGS "-I$(NVBOARD_HOME)/usr/include" \
		-LDFLAGS "$(NVBOARD_ARCHIVE) $(LDFLAGS)" \
		$(MAIN) $(AUTO_BIND) $(TOP)

run: sim
	$(NPC_DIR)/obj_dir/Vtop

wave:
	gtkwave $(NPC_DIR)/waveform.fst

clean:
	rm -rf obj_dir build

.PHONY: sim run wave clean
