NPC_DIR := $(abspath .)
YSYX_HOME := $(abspath $(NPC_DIR)/..)

TOPNAME := top

CPP := $(NPC_DIR)/csrc/$(TOPNAME).cpp 
VERILOG := $(NPC_DIR)/vsrc/$(TOPNAME).v
NXDC := $(NPC_DIR)/constr/$(TOPNAME).nxdc
AUTO_BIND := $(NPC_DIR)/build/auto_bind.cpp

include $(NVBOARD_HOME)/scripts/nvboard.mk
include ../Makefile

.DEFAULT_GOAL := run

$(AUTO_BIND): $(NXDC)
	mkdir -p $(NPC_DIR)/build
	python3 $(NVBOARD_HOME)/scripts/auto_pin_bind.py $< $@

sim: $(AUTO_BIND) $(NVBOARD_ARCHIVE) $(CPP) $(VERILOG)
	$(call git_commit, "sim RTL") # DO NOT REMOVE THIS LINE!!!
	verilator --cc --exe --build --trace-fst \
		--top-module $(TOPNAME) \
		-CFLAGS "-I$(NVBOARD_HOME)/usr/include" \
		-LDFLAGS "$(NVBOARD_ARCHIVE) $(LDFLAGS)" \
		vsrc/top.v vsrc/pc.v vsrc/cmp.v vsrc/ram.v vsrc/rom.v vsrc/seg7.v csrc/diffTest.cpp csrc/sEMU.cpp $(AUTO_BIND)

run: sim
	$(NPC_DIR)/obj_dir/V$(TOPNAME)

wave:
	gtkwave $(NPC_DIR)/waveform.fst

clean:
	rm -rf obj_dir build waveform.fst

.PHONY: sim run wave clean
