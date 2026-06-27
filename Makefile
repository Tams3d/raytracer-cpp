SRCDIR   := src
INCDIR   := include
BUILDDIR := build
BINDIR   := bin
SDLDIR   := extern/SDL3-3.4.10
EIGENDIR := extern/eigen

CXX      := g++
PCH      := $(INCDIR)/core.hpp
PCH_OUT  := $(PCH).gch

SHELL      := cmd.exe
.SHELLFLAGS := /c

BUILD    ?= debug

ifeq ($(BUILD),release)
  OPTFLAGS := -Ofast -DNDEBUG
else
  OPTFLAGS := -O0 -g3
endif

WARNFLAGS := -Wall -Wextra -Wpedantic -Wshadow -Wnull-dereference \
             -Wdouble-promotion -Wformat=2 -Wimplicit-fallthrough \
             -Wnon-virtual-dtor

CXXFLAGS := -std=c++23 $(WARNFLAGS) $(OPTFLAGS) \
            -isystem ./$(SDLDIR)/include \
            -isystem ./$(EIGENDIR) \
            -I./$(INCDIR) \
            -include $(INCDIR)/core.hpp

LDFLAGS  := -L$(SDLDIR)/lib
LDLIBS   := -lSDL3 -mconsole

NPROCS   := $(NUMBER_OF_PROCESSORS)
MAKEFLAGS += -j$(NPROCS)

.DELETE_ON_ERROR:

TARGET := $(BINDIR)/raytracer.exe

SRCS     := $(wildcard $(SRCDIR)/*.cpp)
OBJS     := $(SRCS:$(SRCDIR)/%.cpp=$(BUILDDIR)/%.o)
DEPS     := $(OBJS:.o=.d)

.PHONY: all compile run format lint check clean compiledb kill

all: compile

compile: $(TARGET)

$(TARGET): $(OBJS) | $(BINDIR)
	@-taskkill /F /IM raytracer.exe >NUL 2>&1
	@$(CXX) $(CXXFLAGS) $^ -o $@ $(LDFLAGS) $(LDLIBS)
	@echo   BUILD  $@
	@copy /Y "$(subst /,\,$(SDLDIR))\bin\SDL3.dll" "$(subst /,\,$(BINDIR))" >NUL
	@echo   CP     SDL3.dll

$(BUILDDIR)/%.o: $(SRCDIR)/%.cpp $(PCH_OUT) | $(BUILDDIR)
	@$(CXX) $(CXXFLAGS) -MMD -MP -c $< -o $@
	@echo   BUILD  $<

$(PCH_OUT): $(PCH)
	@$(CXX) $(CXXFLAGS) -x c++-header $< -o $@
	@echo   PCH    $@

$(BUILDDIR):
	@if not exist "$(BUILDDIR)" mkdir "$(BUILDDIR)"

$(BINDIR):
	@if not exist "$(BINDIR)" mkdir "$(BINDIR)"

run: compile
	@"$(subst /,\,$(TARGET))"

kill:
	@-taskkill /F /IM raytracer.exe >NUL 2>&1
	@echo   KILL   $(TARGET)

format:
	@clang-format -i $(SRCDIR)/*.cpp $(SRCDIR)/*.hpp $(INCDIR)/*.hpp
	@echo   FORMAT src include

lint:
	@clang-tidy $(SRCS) -- -std=c++23 -I./$(INCDIR) -isystem ./$(SDLDIR)/include -isystem ./$(EIGENDIR)

check: format lint
	@cppcheck --enable=all --suppress=missingIncludeSystem --std=c++23 -I./$(INCDIR) -I./$(SDLDIR)/include -I./$(EIGENDIR) $(SRCDIR)/ $(INCDIR)/
	@echo   CHECK  done

compiledb:
	@cmake -S . -B $(BUILDDIR)/cmake -G "MinGW Makefiles" -DCMAKE_EXPORT_COMPILE_COMMANDS=ON >NUL 2>&1
	@copy /Y "$(subst /,\,$(BUILDDIR))\cmake\compile_commands.json" . >NUL
	@echo   COMPDB compile_commands.json

clean:
	@-taskkill /F /IM raytracer.exe >NUL 2>&1
	@if exist "$(BUILDDIR)" rmdir /S /Q "$(BUILDDIR)"
	@if exist "$(BINDIR)" rmdir /S /Q "$(BINDIR)"
	@if exist "$(subst /,\,$(PCH_OUT))" del /Q "$(subst /,\,$(PCH_OUT))"
	@echo   CLEAN  done

-include $(DEPS)
