CXX      := g++
CXXFLAGS := -std=c++23 -Wall -Wextra -Wshadow -O2 -g -I./$(INCDIR) -I./$(SDLDIR)/include
LDFLAGS  := -L$(SDLDIR)/lib -lSDL3 -mconsole

SRCDIR   := src
INCDIR   := include
BUILDDIR := build
BINDIR   := bin
SDLDIR   := extern/SDL3-3.4.10

PCH      := $(INCDIR)/core.hpp
PCH_OUT  := $(PCH).gch

ifeq ($(OS),Windows_NT)
  TARGET := $(BINDIR)/raytracer.exe
else
  TARGET := $(BINDIR)/raytracer
endif

SRCS     := $(wildcard $(SRCDIR)/*.cpp)
OBJS     := $(SRCS:$(SRCDIR)/%.cpp=$(BUILDDIR)/%.o)
DEPS     := $(OBJS:.o=.d)

.PHONY: run format lint check clean

compile: $(TARGET)

$(TARGET): $(OBJS) | $(BINDIR)
	@$(CXX) $(CXXFLAGS) $^ -o $@ $(LDFLAGS)
	@echo   BUILD  $@
ifeq ($(OS),Windows_NT)
	@copy /y $(subst /,\,$(SDLDIR))\bin\SDL3.dll $(subst /,\,$(BINDIR)) >nul 2>&1
else
	@cp $(SDLDIR)/bin/SDL3.dll $(BINDIR)/ 2>/dev/null || true
endif
	@echo   CP     SDL3.dll

$(BUILDDIR)/%.o: $(SRCDIR)/%.cpp | $(BUILDDIR)
	@$(CXX) $(CXXFLAGS) -MMD -MP -c $< -o $@
	@echo   BUILD  $<

$(PCH_OUT): $(PCH)
	@$(CXX) $(CXXFLAGS) -x c++-header $< -o $@
	@echo   PCH    $@

pch: $(PCH_OUT)

$(BUILDDIR) $(BINDIR):
	@mkdir $@

run: compile
	@$(TARGET)

format:
	@clang-format -i $(SRCDIR)/*.cpp $(SRCDIR)/*.hpp $(INCDIR)/*.hpp
	@echo   FORMAT src include

lint:
	@clang-tidy $(SRCS) -- -std=c++23 -I./$(INCDIR) -I./$(SDLDIR)/include

check: format lint
	@cppcheck --enable=all --suppress=missingIncludeSystem --std=c++23 -I./$(INCDIR) -I./$(SDLDIR)/include $(SRCDIR)/ $(INCDIR)/
	@echo   CHECK  done

clean:
ifeq ($(OS),Windows_NT)
	@if exist $(BUILDDIR) rmdir /s /q $(BUILDDIR)
	@if exist $(BINDIR) rmdir /s /q $(BINDIR)
	@if exist $(subst /,\,$(PCH_OUT)) del /q $(subst /,\,$(PCH_OUT))
else
	@rm -rf $(BUILDDIR) $(BINDIR) $(PCH_OUT)
endif
	@echo   CLEAN  done

-include $(DEPS)
