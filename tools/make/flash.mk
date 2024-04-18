.PHONY: flash erase verify reset

flash: $(TARGET).hex
	$(WCHISP) flash $(TARGET).hex

erase:
	$(WCHISP) erase

verify: $(TARGET).hex
	$(WCHISP) verify $(TARGET).hex

reset:
	$(WCHISP) reset
