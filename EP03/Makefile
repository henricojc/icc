# Diretórios
SRC_DIR = src
OBJ_DIR = obj
BIN_DIR = bin
SCRIPT_DIR = scripts
SCRIPT_TESTES = executa_testes.sh
SCRIPT_CONVERTE = extrai_metricas_csv.py
SCRIPT_GRAFICOS = gera_graficos.py
CSV_DIR_MONTA = csv/montaSL
CSV_DIR_RESOLVE = csv/resolveSL

# Diretório de distribuição
DISTDIR = hjc23
DISTFILE = $(DISTDIR).tgz

# Programas (sem extensões)
PROGS = ajustePol_v1 ajustePol_v2 gera_entrada

# Caminho do LIKWID
LIKWID_INCLUDE = /home/soft/likwid/include
LIKWID_LIB     = /home/soft/likwid/lib

# Fontes e headers
SRCS = $(wildcard $(SRC_DIR)/*.c)
HDRS = $(wildcard $(SRC_DIR)/*.h)

# Arquivos .o correspondentes
OBJS = $(patsubst $(SRC_DIR)/%.c, $(OBJ_DIR)/%.o, $(SRCS))

# Compilador e flags
CC = gcc
CFLAGS = -O3 -mavx -march=native -I$(SRC_DIR) -DLIKWID_PERFMON -I$(LIKWID_INCLUDE)
LFLAGS = -lm -L$(LIKWID_LIB) -llikwid

.PHONY: all clean purge dist testes

# Compila todos os programas
all: $(addprefix $(BIN_DIR)/, $(PROGS))

# Regra para cada executável
$(BIN_DIR)/%: $(OBJ_DIR)/%.o $(OBJ_DIR)/utils.o
	@mkdir -p $(BIN_DIR)
	$(CC) $(CFLAGS) $^ -o $@ $(LFLAGS)

# Compilação de objetos
$(OBJ_DIR)/%.o: $(SRC_DIR)/%.c $(HDRS)
	@mkdir -p $(OBJ_DIR)
	$(CC) $(CFLAGS) -c $< -o $@


# Executa os testes via script
testes: all
	@echo "Executando script de testes..."
	@bash $(SCRIPT_DIR)/$(SCRIPT_TESTES)

converter:
# Extrai dados e converte para csv
	@echo "Convertendo dados para csv..."
	python3 $(SCRIPT_DIR)/$(SCRIPT_CONVERTE)
	@echo "Conversão concluída. Resultados em '$(CSV_DIR_MONTA)' e '$(CSV_DIR_RESOLVE)'."

graficos:
	@echo "Gerando gráficos a partir das tabelas csv..."
	python3 $(SCRIPT_DIR)/$(SCRIPT_GRAFICOS)
	@echo "Gráficos gerados com sucesso."

# Limpeza parcial
clean:
	@echo "Limpando sujeira ..."
	@rm -f $(OBJ_DIR)/*.o $(BIN_DIR)/* *~ *.bak core

purge: clean
	@echo "Limpando tudo ..."
	@rm -rf $(PROGS) *.o a.out $(DISTDIR) $(DISTDIR).tar $(OBJ_DIR) $(BIN_DIR)	

dist: purge
	@echo "Gerando arquivo compactado ($(DISTFILE)) ..."
	@rm -rf $(DISTDIR) $(DISTFILE)
	@mkdir -p $(DISTDIR)
	@cp -r src scripts Makefile graficos csv LEIAME.md $(DISTDIR)
	@tar -czvf $(DISTFILE) $(DISTDIR)
	@rm -rf $(DISTDIR)
