CC = gcc
CFLAGS = -std=c17 -Wall -Wextra -I$(SRC_DIR)

SRC_DIR = src
SOURCES = $(wildcard $(SRC_DIR)/*.c)

BUILD_DIR = build
REL_DIR = $(BUILD_DIR)/release
DBG_DIR = $(BUILD_DIR)/debug

REL_EXE = $(REL_DIR)/server
DBG_EXE = $(DBG_DIR)/server

REL_OBJS = $(patsubst $(SRC_DIR)/%.c, $(REL_DIR)/%.o, $(SOURCES))
DBG_OBJS = $(patsubst $(SRC_DIR)/%.c, $(DBG_DIR)/%.o, $(SOURCES))

.PHONY : all debug release clean

all : release

release : CFLAGS += -O2
release : $(REL_EXE)

debug : CFLAGS += -g -O0
debug : $(DBG_EXE)

$(REL_EXE) : $(REL_OBJS) | $(REL_DIR)
	@echo "Linking Release $@"
	$(CC) $(CFLAGS) -o $@ $^

$(DBG_EXE) : $(DBG_OBJS) | $(DBG_DIR)
	@echo "Linking Debug $@"
	$(CC) $(CFLAGS) -o $@ $^

$(REL_DIR)/%.o : $(SRC_DIR)/%.c | $(REL_DIR)
	@echo "Compiling $@ to $<"
	$(CC) $(CFLAGS) -MMD -c $< -o $@

$(DBG_DIR)/%.o : $(SRC_DIR)/%.c | $(DBG_DIR)
	@echo "Compiling $@ to $<"
	$(CC) $(CFLAGS) -MMD -c $< -o $@

$(BUILD_DIR) :
	mkdir -p $@

$(REL_DIR) $(DBG_DIR):
	mkdir -p $@

-include $(REL_DIR)/*.d $(DBG_DIR)/*.d

clean : 
	@echo "Cleaning build directory"
	rm -rf $(BUILD_DIR) ; mkdir $(BUILD_DIR)