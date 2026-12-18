###############################################
# Project Root Directories
###############################################

# Where app headers (*.h inclusions) reside
INCLUDE_ROOTDIR = include

# Where app sources (*.c implementations) reside
SOURCE_ROOTDIR = src

# Where library headers && sources reside
LIB_ROOTDIR = lib

# Where objects (*.o compilation outputs) will reside 
OBJECT_ROOTDIR = obj

###############################################
# File Pathfinding
###############################################

# Source pathfinding under SOURCE_ROOTDIR and LIB_ROOTDIR   
APP_SOURCES = $(shell find $(SOURCE_ROOTDIR) -name '*.c')
LIB_SOURCES = $(shell find $(LIB_ROOTDIR) -name '*.c' 2>/dev/null || true)

# Object pathfinding under OBJECT_ROOTDIR, nested like the source paths
APP_OBJECTS = $(APP_SOURCES:$(SOURCE_ROOTDIR)/%.c=$(OBJECT_ROOTDIR)/%.o)
LIB_OBJECTS = $(LIB_SOURCES:$(LIB_ROOTDIR)/%.c=$(OBJECT_ROOTDIR)/$(LIB_ROOTDIR)/%.o)

# Header pathfinding under INCLUDE_ROOTDIR and LIB_ROOTDIR
APP_INCLUDE_DIRS = $(shell find $(INCLUDE_ROOTDIR) -type d 2>/dev/null || true)
LIB_INCLUDE_DIRS = $(shell find $(LIB_ROOTDIR) -type d 2>/dev/null || true)

# Finally group all paths
SOURCES = $(APP_SOURCES) $(LIB_SOURCES)
OBJECTS = $(APP_OBJECTS) $(LIB_OBJECTS)
INCLUDE_DIRS = $(APP_INCLUDE_DIRS) $(LIB_INCLUDE_DIRS)
INCLUDE_FLAGS = $(addprefix -I,$(INCLUDE_DIRS))

EXECUTABLE = programa-principal
RESULTS_DIR = resultados
DATASET_DIR = dataset
DATASET_ERRORS_DIR = dataset-errors

###############################################
# Compiler & Linker Flag Settings
###############################################

# Valgrind isn't compatible with some native instructions (AVX-512), so compile for it with generic optimisation flags
# Otherwise compile with native optimisation flags

COMPILER_FLAGS_BASE    = -W -Wno-discarded-qualifiers -Wno-incompatible-pointer-types-discards-qualifiers \
                         -Wextra -Wshadow -Wpointer-arith -Wcast-qual -Wno-strict-prototypes -Wwrite-strings \
						 -Wformat=2 -Wundef -Wbad-function-cast \
						 -pedantic \
						 $(shell pkg-config --cflags glib-2.0)

COMPILER_FLAGS_GENERIC = -O1 -mno-avx512f -march=x86-64 -mtune=generic $(COMPILER_FLAGS_BASE) 
COMPILER_FLAGS         = -O3 -march=native $(COMPILER_FLAGS_BASE) 

LINKER_FLAGS = $(shell pkg-config --libs glib-2.0) \
               $(shell pkg-config --libs ncurses)

###############################################
# Compilation
###############################################
all: $(EXECUTABLE)

$(EXECUTABLE): directories $(OBJECTS)
#	@echo "LINKING OBJECTS INTO EXECUTABLE: $@"
	@gcc $(OBJECTS) -o $@ $(LINKER_FLAGS)
	@echo "BUILD COMPLETED.\n"

$(OBJECT_ROOTDIR)/%.o: $(SOURCE_ROOTDIR)/%.c | $(OBJECT_ROOTDIR)
#	@echo "COMPILING SOURCE INTO OBJECT: $< -> $@"
	@mkdir -p $(dir $@)
	@gcc $(COMPILER_FLAGS) $(INCLUDE_FLAGS) -c $< -o $@

$(OBJECT_ROOTDIR)/$(LIB_ROOTDIR)/%.o: $(LIB_ROOTDIR)/%.c | $(OBJECT_ROOTDIR)
#	@echo "COMPILING LIBRARY INTO OBJECT: $< -> $@"
	@mkdir -p $(dir $@)
	@gcc $(COMPILER_FLAGS) $(INCLUDE_FLAGS) -c $< -o $@

###############################################
# Valgrind-compatible Compilation
###############################################

OBJECTS_GENERIC = $(APP_OBJECTS:$(OBJECT_ROOTDIR)/%.o=$(OBJECT_ROOTDIR)/%.generic.o) \
                  $(LIB_OBJECTS:$(OBJECT_ROOTDIR)/$(LIB_ROOTDIR)/%.o=$(OBJECT_ROOTDIR)/$(LIB_ROOTDIR)/%.generic.o)

$(OBJECT_ROOTDIR)/%.generic.o: $(SOURCE_ROOTDIR)/%.c | $(OBJECT_ROOTDIR)
#	@echo "COMPILING SOURCE INTO GENERIC OBJECT: $< -> $@"
	@mkdir -p $(dir $@)
	@gcc $(COMPILER_FLAGS_GENERIC) $(INCLUDE_FLAGS) -c $< -o $@

$(OBJECT_ROOTDIR)/$(LIB_ROOTDIR)/%.generic.o: $(LIB_ROOTDIR)/%.c | $(OBJECT_ROOTDIR)
#	@echo "COMPILING LIBRARY INTO GENERIC OBJECT: $< -> $@"
	@mkdir -p $(dir $@)
	@gcc $(COMPILER_FLAGS_GENERIC) $(INCLUDE_FLAGS) -c $< -o $@

###############################################
# Set Up Required Directories
###############################################

directories: $(OBJECT_ROOTDIR) $(RESULTS_DIR) $(EXPECTED_RESULTS_DIR) $(DATASET_DIR) $(DATASET_ERRORS_DIR)

$(OBJECT_ROOTDIR):
#	@echo "CREATING ROOT DIRECTORY FOR OBJECTS."
	@mkdir -p $(OBJECT_ROOTDIR)

$(RESULTS_DIR):
#	@echo "CREATING DIRECTORY FOR RESULTS."
	@mkdir -p $(RESULTS_DIR)

$(EXPECTED_RESULTS_DIR): 
#	@echo "CREATING DIRECTORY FOR EXPECTED RESULTS."
	@mkdir -p $(EXPECTED_RESULTS_DIR)

$(DATASET_DIR):
#	@echo "CREATING DIRECTORY FOR DATASETS."
	@mkdir -p $(DATASET_DIR)

$(DATASET_ERRORS_DIR):
#	@echo "CREATING DIRECTORY FOR DATASET ERRORS."
	@mkdir -p $(DATASET_ERRORS_DIR)

###############################################
# Tools
###############################################
clean:
	@rm -rf $(EXECUTABLE)
	@rm -rf $(OBJECT_ROOTDIR)
	@rm -f resultados/*

# to pass inline args: ` make run ARGS="foo bar" ` passes argv=["foo", "bar"]
run: $(EXECUTABLE)
	@./$(EXECUTABLE) $(ARGS)

clean-run: clean run

valgrind: clean $(OBJECTS_GENERIC)
	@gcc $(OBJECTS_GENERIC) -o $(EXECUTABLE) $(LINKER_FLAGS)
	@valgrind                                        \
	    --leak-check=full                            \
	    --show-leak-kinds=definite,possible,indirect \
	    --track-origins=yes                          \
	    --sim-hints=lax-ioctls                       \
	    ./$(EXECUTABLE) $(ARGS)

# Callgrind profiling (CPU bottleneck analysis)
callgrind: clean $(OBJECTS_GENERIC)
	@gcc $(OBJECTS_GENERIC) -o $(EXECUTABLE) $(LINKER_FLAGS)
	@valgrind \
	    --tool=callgrind \
	    --callgrind-out-file=callgrind.out.$(EXECUTABLE) \
	    --dump-instr=yes \
	    --collect-jumps=yes \
	    --simulate-cache=yes \
	    --branch-sim=yes \
	    ./$(EXECUTABLE) $(ARGS)
	@echo "Callgrind profiling complete!"
	@echo "Output file: callgrind.out.$(EXECUTABLE)"
	@echo "Analyze with: kcachegrind callgrind.out.$(EXECUTABLE)"
	@echo "or with: callgrind_annotate callgrind.out.$(EXECUTABLE)"

# Quick Callgrind with cache simulation only
callgrind-cache: clean $(OBJECTS_GENERIC)
	@gcc $(OBJECTS_GENERIC) -o $(EXECUTABLE) $(LINKER_FLAGS)
	@valgrind \
	    --tool=callgrind \
	    --cache-sim=yes \
	    --branch-sim=yes \
	    --callgrind-out-file=callgrind.cache.out.$(EXECUTABLE) \
	    ./$(EXECUTABLE) $(ARGS)

# Callgrind with visualization
callgrind-visual: callgrind
	@which kcachegrind >/dev/null 2>&1 && \
	    kcachegrind callgrind.out.$(EXECUTABLE) & \
	    || echo "KCachegrind not installed. Try: sudo apt install kcachegrind"

# Text-based Callgrind analysis
callgrind-annotate: callgrind
	@callgrind_annotate --auto=yes --inclusive=yes \
	    callgrind.out.$(EXECUTABLE) | head -100

# Perf profiling
perf: $(EXECUTABLE)
	@perf record -g -F 99 --call-graph dwarf ./$(EXECUTABLE) $(ARGS)
	@echo "Perf profiling complete!"
	@echo "Analyze with: perf report -g graph,0.5"

# Build with debugging symbols and optimization for profiling
profile: COMPILER_FLAGS := $(COMPILER_FLAGS_BASE) -O2 -g -fno-omit-frame-pointer
profile: clean $(OBJECTS)
	@gcc $(OBJECTS) -o $(EXECUTABLE) $(LINKER_FLAGS) -g
	@echo "Optimized debug build ready for profiling"

# Clean profiling outputs
clean-profile:
	@rm -f callgrind.out.* perf.data perf.data.old out.perf-folded flamegraph.svg
	@rm -f gmon.out cachegrind.out.* massif.out.*

###############################################
# Debug Stuff
###############################################
print-sources:
	@echo "APP SOURCE FILES:"
	@echo $(APP_SOURCES)
	@echo "LIB SOURCE FILES:"
	@echo $(LIB_SOURCES)
	@echo "ALL SOURCE FILES:"
	@echo $(SOURCES)

print-objects:
	@echo "OBJECT FILES:"
	@echo $(OBJECTS)

print-includes:
	@echo "INCLUDE DIRECTORIES:"
	@echo $(INCLUDE_DIRS)
	@echo "INCLUDE FLAGS:"
	@echo $(INCLUDE_FLAGS)

###############################################
# Misc
###############################################
.PHONY: all clean distclean print-sources print-objects print-includes directories valgrind \
        callgrind callgrind-cache callgrind-visual callgrind-annotate perf profile clean-profile