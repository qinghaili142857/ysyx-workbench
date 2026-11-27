NPC_DIR := $(abspath $(dir $(lastword $(MAKEFILE_LIST))))
MAIN := $(NPC_DIR)/csrc/main.cpp
TOP := $(NPC_DIR)/vsrc/top.v

all:
	@echo "Write this Makefile by your self."

sim:
	$(call git_commit, "sim RTL") # DO NOT REMOVE THIS LINE!!!
	verilator --cc --exe --build --trace-fst \
		--top-module top \
		$(MAIN) $(TOP)

include ../Makefile

run: sim
	$(NPC_DIR)/obj_dir/Vtop

wave: run
	gtkwave $(NPC_DIR)/waveform.fst