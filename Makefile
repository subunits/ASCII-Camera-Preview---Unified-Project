# ASCII Camera Preview - Unified Build Configuration

CC       = gcc
CFLAGS   = -Wall -Wextra -std=c99 -O2 -lm
LDFLAGS  = -lm

# Directories
SRCDIR   = .
OBJDIR   = build
BINDIR   = bin

# Files
SOURCES  = ascii_camera.c demo.c
OBJECTS  = $(SOURCES:%.c=$(OBJDIR)/%.o)
TARGET   = $(BINDIR)/ascii_preview

# Create directories if they don't exist
$(OBJDIR):
	@mkdir -p $(OBJDIR)

$(BINDIR):
	@mkdir -p $(BINDIR)

# Default target
all: $(TARGET)
	@echo "✓ Build complete: $(TARGET)"

# Link executable
$(TARGET): $(OBJECTS) | $(BINDIR)
	$(CC) $(CFLAGS) $(OBJECTS) -o $@ $(LDFLAGS)
	@echo "✓ Linked $@"

# Compile source files
$(OBJDIR)/%.o: $(SRCDIR)/%.c | $(OBJDIR)
	$(CC) $(CFLAGS) -c $< -o $@
	@echo "✓ Compiled $<"

# Run the demo
run: $(TARGET)
	@echo "Running ASCII camera preview..."
	@$(TARGET)

# Clean build artifacts
clean:
	rm -rf $(OBJDIR) $(BINDIR)
	@echo "✓ Cleaned build artifacts"

# Rebuild everything
rebuild: clean all
	@echo "✓ Rebuild complete"

# Display usage
help:
	@echo "ASCII Camera Preview - Build Commands"
	@echo ""
	@echo "  make        - Build the project"
	@echo "  make run    - Build and run the demo"
	@echo "  make clean  - Remove build artifacts"
	@echo "  make rebuild - Clean and rebuild"
	@echo "  make help   - Show this message"

.PHONY: all run clean rebuild help
