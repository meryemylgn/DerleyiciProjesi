CC = gcc
YACC = yacc
LEX = lex

# Hedef dosyalar
TARGET = compiler
YACC_FILE = parser.y
LEX_FILE = lexer.l

# Otomatik üretilen dosyalar
YACC_OUTPUT = y.tab.c y.tab.h
LEX_OUTPUT = lex.yy.c

# Derleme kuralları
all: $(TARGET)

$(TARGET): $(YACC_OUTPUT) $(LEX_OUTPUT)
	$(CC) -o $(TARGET) y.tab.c lex.yy.c -lfl

$(YACC_OUTPUT): $(YACC_FILE)
	$(YACC) -d $(YACC_FILE)

$(LEX_OUTPUT): $(LEX_FILE)
	$(LEX) $(LEX_FILE)

# Test çalıştırma
test: $(TARGET)
	./$(TARGET) < test_input.c

# Temizleme
clean:
	rm -f $(TARGET) $(YACC_OUTPUT) $(LEX_OUTPUT)

# Debug versiyonu
debug: CFLAGS += -g -DDEBUG
debug: $(TARGET)

.PHONY: all clean test debug
