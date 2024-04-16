.PHONY: flash erase verify reset

flash: $(TARGET).hex
	$(WCHISP) flash $(TARGET).hex

