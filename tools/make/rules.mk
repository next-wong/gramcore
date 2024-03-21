.PHONY: all clean size

all: $(TARGET).hex $(TARGET).bin

$(BUILD_DIR)/obj/%.o: $(TOP)/%.c
	@mkdir -p $(dir $@)
	$(CC) $(CFLAGS) -c $< -o $@

