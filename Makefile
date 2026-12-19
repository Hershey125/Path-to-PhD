# Linux x86-64 (GitHub Codespaces). npm only unpacks the native C header and library.
CXX ?= g++
CXXFLAGS ?= -std=c++11 -Wall -Wextra -O2
VERSION := 0.9.19
NATIVE := .build/node_modules/@opentui/core-linux-x64
APP := .build/path-to-phd
SOURCES := $(wildcard *.cpp)

.PHONY: all run demo text
all: $(APP)

.build/opentui-$(VERSION): Makefile
	@mkdir -p .build
	npm install --ignore-scripts --no-save --no-package-lock --no-fund --no-audit --prefix .build @opentui/core-linux-x64@$(VERSION)
	@test -f $(NATIVE)/opentui.h && test -f $(NATIVE)/libopentui.so
	@touch $@

$(APP): $(SOURCES) $(wildcard *.h) .build/opentui-$(VERSION)
	$(CXX) $(CXXFLAGS) -I$(NATIVE) $(SOURCES) -L$(NATIVE) -Wl,-rpath,'$$ORIGIN/node_modules/@opentui/core-linux-x64' -lopentui -o $@

run: $(APP)
	@$(APP)
demo: $(APP)
	@$(APP) --demo
text: $(APP)
	@$(APP) --text
