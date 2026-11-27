CC := clang

SRC_ROOT := source
BUILD_ROOT := build
INCLUDE_DIR := include
DEP_DIR := ./.deps
TARGET_DIR := $(BUILD_ROOT)
TARGET := mutil
TARGETS := $(TARGET_DIR)/lib/lib$(TARGET).a $(TARGET_DIR)/lib/lib$(TARGET).so $(TARGET_DIR)/bin/$(TARGET).out

SRC_FILES := $(shell find $(SRC_ROOT) -name "*.c")
HEADER_FILES := $(shell find $(SRC_ROOT) -name "*.h")
OBJ_FILES := $(patsubst $(SRC_ROOT)/%.c, $(BUILD_ROOT)/%.o, $(SRC_FILES))
DEP_FILES := $(patsubst $(SRC_ROOT)/%.c, $(DEP_DIR)/%.d, $(SRC_FILES))

OBJ_DIRS := $(sort $(dir $(OBJ_FILES)))

PRECOMPILE:= 
CPPFLAGS:=
CFLAGS := -std=c23 $(IFLAGS) -Wno-parentheses
IFLAGS := -I$(INCLUDE_DIR) -isystem $(INCLUDE_DIR)
LDFLAGS :=
DEPFLAGS := -MMD -MP -E
COMPILE := $(PRECOMPILE) $(CC) $(CFLAGS) $(CPPFLAGS)

all:

# generate make dependencies
$(DEP_DIR)/%.d: $(SRC_ROOT)/%.c | $(DIRS)
	$(PRECOMPILE) $(CC) $(CFLAGS) $(CPPFLAGS) $(DEPFLAGS) -MT $(BUILD_ROOT)/$*.o -MT $(BUILD_ROOT)/$*.d $(DEPFLAGS) $(IFLAGS) -MF $@ $< -o /dev/null

$(BUILD_ROOT)/%.o: $(SRC_ROOT)/%.c $(DEP_DIR)/%.d | $(DIRS)
	$(PRECOMPILE) $(CC) $(CFLAGS) $(CPPFLAGS) $(IFLAGS) -c $< -o $(BUILD_ROOT)/$*.o

#build targets
%.out: $(OBJ_FILES)
	mkdir -p $(@D)
	$(CC) $(CPPFLAGS) $(CFLAGS) $(IFLAGS) $(LDFLAGS) $^ -o $@
lib%.a: $(OBJ_FILES)
	mkdir -p $(@D)
	ar -rcs $@ $^
lib%.so: $(OBJ_FILES)
	mkdir -p $(@D)
	$(CC) $(CPPFLAGS) -fPIC -shared $(CFLAGS) $(LDFLAGS) $^ -o $@

DIRS:= $(sort $(dir $(BUILD_ROOT) $(OBJ_DIRS) $(TARGET_DIR)))

# create file tree
$(DIRS):
	mkdir -p $@

# make 'all' the default target
.PHONY: all
all: $(DIRS) $(DEP_FILES) $(TARGETS)

.PHONY: clean
clean:
	rm -rf $(BUILD_ROOT)



.PHONY: bear
bear: PRECOMPILE := bear -a --
bear: all

.PHONY: debug
debug: CFLAGS+=-fsanitize=address,undefined -g -O0
debug: clean all
	$(TARGET_DIR)/bin/$(TARGET).out

release: CFLAGS+=-O3 -DNDEBUG
release: clean all

install: 

.SUFFIXES:

-include $(DEP_FILES)
