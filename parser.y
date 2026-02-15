%{
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdarg.h>

// Global değişkenler
int line_num = 1;
int temp_count = 0;
int label_count = 0;
int semantic_errors = 0;

// AST düğüm türleri
typedef enum {
    NODE_PROGRAM, NODE_DECLARATION, NODE_ASSIGNMENT, NODE_EXPRESSION,
    NODE_BINARY_OP, NODE_UNARY_OP, NODE_IDENTIFIER, NODE_INTEGER,
    NODE_FLOAT, NODE_IF, NODE_FOR, NODE_WHILE, NODE_BLOCK
} NodeType;

// AST düğümü
typedef struct ASTNode {
    NodeType type;
    char* value;
    char* data_type;
    struct ASTNode* left;
    struct ASTNode* right;
    struct ASTNode* third;
    struct ASTNode* next;
} ASTNode;

// Sembol tablosu
typedef struct symbol {
    char name[50];
    char type[20];
    char category[20];
    int line;
    struct symbol* next;
} Symbol;

Symbol* symbol_table = NULL;

// Fonksiyon bildirimleri
void yyerror(const char* s);
int yylex();
ASTNode* create_node(NodeType type, char* value);
void print_ast(ASTNode* node, int depth);
void add_symbol(char* name, char* type, char* category, int line);
Symbol* lookup_symbol(char* name);
void print_symbol_table();
void semantic_analysis(ASTNode* node);
void generate_code(ASTNode* node);
char* new_temp();
char* new_label();
char* get_type(ASTNode* node);
void type_check(ASTNode* left, ASTNode* right, char* op);

%}

%union {
    int ival;
    float fval;
    char sval[100];
    struct ASTNode* node;
}

%token <ival> INTEGER
%token <fval> FLOAT
%token <sval> IDENTIFIER
%token INT_TYPE FLOAT_TYPE
%token IF ELSE FOR WHILE RETURN MAIN
%token PLUS MINUS MULTIPLY DIVIDE MODULO
%token ASSIGN EQ NE LT GT LE GE AND OR NOT
%token LPAREN RPAREN LBRACE RBRACE LBRACKET RBRACKET
%token SEMICOLON COMMA

%left OR
%left AND
%left EQ NE
%left LT GT LE GE
%left PLUS MINUS
%left MULTIPLY DIVIDE MODULO
%right NOT UMINUS

%type <node> program declaration_list declaration variable_declaration
%type <node> statement_list statement assignment_statement
%type <node> if_statement for_statement while_statement block
%type <node> arithmetic_expression term factor

%start program

%%

program:
    INT_TYPE MAIN LPAREN RPAREN LBRACE declaration_list statement_list RBRACE
    {
        $$ = create_node(NODE_PROGRAM, "main");
        $$->left = $6;   // declarations
        $$->right = $7;  // statements
        
        printf("\n=== SEMANTIC ANALYSIS ===\n");
        semantic_analysis($$);
        
        printf("\n=== SYMBOL TABLE ===\n");
        print_symbol_table();
        
        printf("\n=== ABSTRACT SYNTAX TREE ===\n");
        print_ast($$, 0);
        
        printf("\n=== INTERMEDIATE CODE GENERATION ===\n");
        generate_code($$);
        
        if (semantic_errors > 0) {
            printf("\nCompilation failed with %d semantic errors.\n", semantic_errors);
        } else {
            printf("\nCompilation successful!\n");
        }
    }
    ;

declaration_list:
    /* empty */ { $$ = NULL; }
    | declaration_list declaration
    {
        if ($1 == NULL) {
            $$ = $2;
        } else {
            ASTNode* temp = $1;
            while (temp->next != NULL) temp = temp->next;
            temp->next = $2;
            $$ = $1;
        }
    }
    ;

declaration:
    variable_declaration SEMICOLON { $$ = $1; }
    ;

variable_declaration:
    INT_TYPE IDENTIFIER
    {
        $$ = create_node(NODE_DECLARATION, $2);
        $$->data_type = strdup("int");
        add_symbol($2, "int", "variable", line_num);
    }
    | FLOAT_TYPE IDENTIFIER
    {
        $$ = create_node(NODE_DECLARATION, $2);
        $$->data_type = strdup("float");
        add_symbol($2, "float", "variable", line_num);
    }
    | INT_TYPE IDENTIFIER ASSIGN arithmetic_expression
    {
        $$ = create_node(NODE_DECLARATION, $2);
        $$->data_type = strdup("int");
        $$->right = $4;
        add_symbol($2, "int", "variable", line_num);
    }
    | FLOAT_TYPE IDENTIFIER ASSIGN arithmetic_expression
    {
        $$ = create_node(NODE_DECLARATION, $2);
        $$->data_type = strdup("float");
        $$->right = $4;
        add_symbol($2, "float", "variable", line_num);
    }
    ;

statement_list:
    /* empty */ { $$ = NULL; }
    | statement_list statement
    {
        if ($1 == NULL) {
            $$ = $2;
        } else {
            ASTNode* temp = $1;
            while (temp->next != NULL) temp = temp->next;
            temp->next = $2;
            $$ = $1;
        }
    }
    ;

statement:
    assignment_statement SEMICOLON { $$ = $1; }
    | if_statement { $$ = $1; }
    | for_statement { $$ = $1; }
    | while_statement { $$ = $1; }
    | block { $$ = $1; }
    | arithmetic_expression SEMICOLON { $$ = $1; }
    ;

assignment_statement:
    IDENTIFIER ASSIGN arithmetic_expression
    {
        $$ = create_node(NODE_ASSIGNMENT, $1);
        $$->right = $3;
    }
    ;

if_statement:
    IF LPAREN arithmetic_expression RPAREN statement
    {
        $$ = create_node(NODE_IF, "if");
        $$->left = $3;   // condition
        $$->right = $5;  // then statement
    }
    | IF LPAREN arithmetic_expression RPAREN statement ELSE statement
    {
        $$ = create_node(NODE_IF, "if");
        $$->left = $3;   // condition
        $$->right = $5;  // then statement
        $$->third = $7;  // else statement
    }
    ;

for_statement:
    FOR LPAREN assignment_statement SEMICOLON arithmetic_expression SEMICOLON assignment_statement RPAREN statement
    {
        $$ = create_node(NODE_FOR, "for");
        $$->left = $3;   // initialization
        // Condition ve increment için bir wrapper node oluştur
        ASTNode* wrapper = create_node(NODE_EXPRESSION, "for_wrapper");
        wrapper->left = $5;  // condition
        wrapper->right = $7; // increment
        $$->right = wrapper;
        $$->third = $9;  // body
    }
    ;

while_statement:
    WHILE LPAREN arithmetic_expression RPAREN statement
    {
        $$ = create_node(NODE_WHILE, "while");
        $$->left = $3;   // condition
        $$->right = $5;  // body
    }
    ;

block:
    LBRACE statement_list RBRACE
    {
        $$ = create_node(NODE_BLOCK, "block");
        $$->left = $2;
    }
    ;

arithmetic_expression:
    term { $$ = $1; }
    | arithmetic_expression PLUS term
    {
        $$ = create_node(NODE_BINARY_OP, "+");
        $$->left = $1;
        $$->right = $3;
    }
    | arithmetic_expression MINUS term
    {
        $$ = create_node(NODE_BINARY_OP, "-");
        $$->left = $1;
        $$->right = $3;
    }
    | arithmetic_expression EQ term
    {
        $$ = create_node(NODE_BINARY_OP, "==");
        $$->left = $1;
        $$->right = $3;
    }
    | arithmetic_expression NE term
    {
        $$ = create_node(NODE_BINARY_OP, "!=");
        $$->left = $1;
        $$->right = $3;
    }
    | arithmetic_expression LT term
    {
        $$ = create_node(NODE_BINARY_OP, "<");
        $$->left = $1;
        $$->right = $3;
    }
    | arithmetic_expression GT term
    {
        $$ = create_node(NODE_BINARY_OP, ">");
        $$->left = $1;
        $$->right = $3;
    }
    | arithmetic_expression LE term
    {
        $$ = create_node(NODE_BINARY_OP, "<=");
        $$->left = $1;
        $$->right = $3;
    }
    | arithmetic_expression GE term
    {
        $$ = create_node(NODE_BINARY_OP, ">=");
        $$->left = $1;
        $$->right = $3;
    }
    ;

term:
    factor { $$ = $1; }
    | term MULTIPLY factor
    {
        $$ = create_node(NODE_BINARY_OP, "*");
        $$->left = $1;
        $$->right = $3;
    }
    | term DIVIDE factor
    {
        $$ = create_node(NODE_BINARY_OP, "/");
        $$->left = $1;
        $$->right = $3;
    }
    | term MODULO factor
    {
        $$ = create_node(NODE_BINARY_OP, "%");
        $$->left = $1;
        $$->right = $3;
    }
    ;

factor:
    INTEGER
    {
        $$ = create_node(NODE_INTEGER, NULL);
        $$->value = malloc(20);
        sprintf($$->value, "%d", $1);
        $$->data_type = strdup("int");
    }
    | FLOAT
    {
        $$ = create_node(NODE_FLOAT, NULL);
        $$->value = malloc(20);
        sprintf($$->value, "%.2f", $1);
        $$->data_type = strdup("float");
    }
    | IDENTIFIER
    {
        $$ = create_node(NODE_IDENTIFIER, $1);
    }
    | LPAREN arithmetic_expression RPAREN { $$ = $2; }
    | MINUS factor
    {
        $$ = create_node(NODE_UNARY_OP, "-");
        $$->right = $2;
    }
    ;

%%

// AST fonksiyonları
ASTNode* create_node(NodeType type, char* value) {
    ASTNode* node = malloc(sizeof(ASTNode));
    node->type = type;
    node->value = value ? strdup(value) : NULL;
    node->data_type = NULL;
    node->left = NULL;
    node->right = NULL;
    node->third = NULL;
    node->next = NULL;
    return node;
}

void print_ast(ASTNode* node, int depth) {
    if (node == NULL) return;
    
    for (int i = 0; i < depth; i++) printf("  ");
    
    switch (node->type) {
        case NODE_PROGRAM: printf("PROGRAM: %s\n", node->value); break;
        case NODE_DECLARATION: printf("DECLARATION: %s (%s)\n", node->value, node->data_type); break;
        case NODE_ASSIGNMENT: printf("ASSIGNMENT: %s\n", node->value); break;
        case NODE_BINARY_OP: printf("BINARY_OP: %s\n", node->value); break;
        case NODE_UNARY_OP: printf("UNARY_OP: %s\n", node->value); break;
        case NODE_IDENTIFIER: printf("IDENTIFIER: %s\n", node->value); break;
        case NODE_INTEGER: printf("INTEGER: %s\n", node->value); break;
        case NODE_FLOAT: printf("FLOAT: %s\n", node->value); break;
        case NODE_IF: printf("IF\n"); break;
        case NODE_FOR: printf("FOR\n"); break;
        case NODE_WHILE: printf("WHILE\n"); break;
        case NODE_BLOCK: printf("BLOCK\n"); break;
        default: printf("UNKNOWN\n"); break;
    }
    
    print_ast(node->left, depth + 1);
    print_ast(node->right, depth + 1);
    print_ast(node->third, depth + 1);
    print_ast(node->next, depth);
}

// Sembol tablosu fonksiyonları
void add_symbol(char* name, char* type, char* category, int line) {
    // Çoklu tanım kontrolü
    if (lookup_symbol(name) != NULL) {
        printf("Semantic Error: Variable '%s' already declared at line %d\n", name, line);
        semantic_errors++;
        return;
    }
    
    Symbol* new_symbol = malloc(sizeof(Symbol));
    strcpy(new_symbol->name, name);
    strcpy(new_symbol->type, type);
    strcpy(new_symbol->category, category);
    new_symbol->line = line;
    new_symbol->next = symbol_table;
    symbol_table = new_symbol;
}

Symbol* lookup_symbol(char* name) {
    Symbol* current = symbol_table;
    while (current != NULL) {
        if (strcmp(current->name, name) == 0) {
            return current;
        }
        current = current->next;
    }
    return NULL;
}

void print_symbol_table() {
    printf("%-15s %-10s %-15s %-10s\n", "Name", "Type", "Category", "Line");
    printf("------------------------------------------------\n");
    
    Symbol* current = symbol_table;
    while (current != NULL) {
        printf("%-15s %-10s %-15s %-10d\n", 
               current->name, current->type, current->category, current->line);
        current = current->next;
    }
}

// Anlamsal analiz
void semantic_analysis(ASTNode* node) {
    if (node == NULL) return;
    
    switch (node->type) {
        case NODE_IDENTIFIER: {
            Symbol* sym = lookup_symbol(node->value);
            if (sym == NULL) {
                printf("Semantic Error: Undeclared variable '%s' at line %d\n", 
                       node->value, line_num);
                semantic_errors++;
            } else {
                node->data_type = strdup(sym->type);
            }
            break;
        }
        case NODE_ASSIGNMENT: {
            Symbol* sym = lookup_symbol(node->value);
            if (sym == NULL) {
                printf("Semantic Error: Undeclared variable '%s' at line %d\n", 
                       node->value, line_num);
                semantic_errors++;
            } else {
                semantic_analysis(node->right);
                type_check(node, node->right, "=");
            }
            break;
        }
        case NODE_BINARY_OP: {
            semantic_analysis(node->left);
            semantic_analysis(node->right);
            type_check(node->left, node->right, node->value);
            
            // Sonuç tipini belirle
            char* left_type = get_type(node->left);
            char* right_type = get_type(node->right);
            
            if (left_type && right_type) {
                if (strcmp(left_type, "float") == 0 || strcmp(right_type, "float") == 0) {
                    node->data_type = strdup("float");
                } else {
                    node->data_type = strdup("int");
                }
            }
            break;
        }
    }
    
    semantic_analysis(node->left);
    semantic_analysis(node->right);
    semantic_analysis(node->third);
    semantic_analysis(node->next);
}

char* get_type(ASTNode* node) {
    if (node == NULL) return NULL;
    return node->data_type;
}

void type_check(ASTNode* left, ASTNode* right, char* op) {
    char* left_type = get_type(left);
    char* right_type = get_type(right);
    
    if (left_type && right_type) {
        if (strcmp(op, "%") == 0) {
            if (strcmp(left_type, "float") == 0 || strcmp(right_type, "float") == 0) {
                printf("Semantic Error: Modulo operation not allowed with float operands at line %d\n", line_num);
                semantic_errors++;
            }
        }
    }
}

// Ara kod üretimi
char* new_temp() {
    char* temp = malloc(10);
    sprintf(temp, "t%d", temp_count++);
    return temp;
}

char* new_label() {
    char* label = malloc(10);
    sprintf(label, "L%d", label_count++);
    return label;
}

void generate_code(ASTNode* node) {
    if (node == NULL) return;
    
    switch (node->type) {
        case NODE_PROGRAM:
            printf("// Generated Three-Address Code\n");
            printf("BEGIN MAIN\n");
            generate_code(node->left);  // declarations
            generate_code(node->right); // statements
            printf("END MAIN\n");
            break;
            
        case NODE_DECLARATION:
            if (node->right != NULL) {
                generate_code(node->right);
                printf("%s = %s\n", node->value, 
                       node->right->type == NODE_IDENTIFIER ? node->right->value : 
                       new_temp());
            }
            break;
            
        case NODE_ASSIGNMENT:
            generate_code(node->right);
            printf("%s = %s\n", node->value, 
                   node->right->type == NODE_IDENTIFIER ? node->right->value : 
                   new_temp());
            break;
            
        case NODE_BINARY_OP: {
            generate_code(node->left);
            generate_code(node->right);
            char* temp = new_temp();
            char* left_val = (node->left->type == NODE_IDENTIFIER || 
                             node->left->type == NODE_INTEGER || 
                             node->left->type == NODE_FLOAT) ? 
                             node->left->value : new_temp();
            char* right_val = (node->right->type == NODE_IDENTIFIER || 
                              node->right->type == NODE_INTEGER || 
                              node->right->type == NODE_FLOAT) ? 
                              node->right->value : new_temp();
            printf("%s = %s %s %s\n", temp, left_val, node->value, right_val);
            break;
        }
            
        case NODE_IF: {
            generate_code(node->left); // condition
            char* false_label = new_label();
            char* end_label = new_label();
            printf("IF NOT %s GOTO %s\n", 
                   node->left->type == NODE_IDENTIFIER ? node->left->value : new_temp(), 
                   false_label);
            generate_code(node->right); // then
            if (node->third) {
                printf("GOTO %s\n", end_label);
                printf("%s:\n", false_label);
                generate_code(node->third); // else
                printf("%s:\n", end_label);
            } else {
                printf("%s:\n", false_label);
            }
            break;
        }
            
        case NODE_FOR: {
            char* loop_label = new_label();
            char* end_label = new_label();
            
            generate_code(node->left); // initialization
            printf("%s:\n", loop_label);
            
            if (node->right && node->right->left) {
                generate_code(node->right->left); // condition
                printf("IF NOT %s GOTO %s\n", new_temp(), end_label);
            }
            
            generate_code(node->third); // body
            
            if (node->right && node->right->right) {
                generate_code(node->right->right); // increment
            }
            
            printf("GOTO %s\n", loop_label);
            printf("%s:\n", end_label);
            break;
        }
            
        case NODE_WHILE: {
            char* loop_label = new_label();
            char* end_label = new_label();
            
            printf("%s:\n", loop_label);
            generate_code(node->left); // condition
            printf("IF NOT %s GOTO %s\n", new_temp(), end_label);
            generate_code(node->right); // body
            printf("GOTO %s\n", loop_label);
            printf("%s:\n", end_label);
            break;
        }
    }
    
    generate_code(node->next);
}

void yyerror(const char* s) {
    printf("Parse Error: %s at line %d\n", s, line_num);
}

int main() {
    printf("C Compiler with Lex and Yacc\n");
    printf("=============================\n");
    printf("Enter your C code (Ctrl+D to finish):\n");
    
    return yyparse();
}
