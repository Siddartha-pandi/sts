.PHONY: all clean build release debug

BUILD_DIR = build
DEBUG_DIR = $(BUILD_DIR)/Desktop_Qt_6_10_1-Debug
RELEASE_DIR = $(BUILD_DIR)/Desktop_Qt_6_10_1-Release
QT6_QMAKE = /home/siddartha/Qt/6.10.1/gcc_64/bin/qmake

all: debug

debug: $(DEBUG_DIR)/Makefile
	$(MAKE) -C $(DEBUG_DIR)

release: $(RELEASE_DIR)/Makefile
	$(MAKE) -C $(RELEASE_DIR)

$(DEBUG_DIR)/Makefile: | $(DEBUG_DIR)
	cd $(DEBUG_DIR) && $(QT6_QMAKE) -config debug ../../sts.pro

$(RELEASE_DIR)/Makefile: | $(RELEASE_DIR)
	cd $(RELEASE_DIR) && $(QT6_QMAKE) -config release ../../sts.pro

$(DEBUG_DIR) $(RELEASE_DIR):
	mkdir -p $@

clean:
	rm -rf $(BUILD_DIR)

run: debug
	LD_LIBRARY_PATH=/home/siddartha/Qt/6.10.1/gcc_64/lib:$$LD_LIBRARY_PATH \
	./$(DEBUG_DIR)/sts

help:
	@echo "Available targets:"
	@echo "  all     - Build debug version (default)"
	@echo "  debug   - Build debug version"
	@echo "  release - Build release version"
	@echo "  clean   - Remove build directory"
	@echo "  run     - Build and run debug version"
	@echo "  help    - Show this help message"
