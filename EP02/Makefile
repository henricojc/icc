# PROGRAMA
    PROG = resolveEDO
    OBJS = resolveEDO.o edo.o utils.o # mod1.o mod2.o

# Caminho do LIKWID
LIKWID_INCLUDE = /home/soft/likwid/include
LIKWID_LIB     = /home/soft/likwid/lib

# Compilador
    CC     = gcc

# Flags para compilação com suporte a LIKWID
CFLAGS = -O0 -DLIKWID_PERFMON -I$(LIKWID_INCLUDE)
LFLAGS = -L$(LIKWID_LIB) -llikwid -lm

# Lista de arquivos para distribuição. Acrescentar mais arquivos se necessário.
DISTFILES = *.c *.h LEIAME* Makefile run_likwid.sh
DISTDIR = hjc23

.PHONY: clean purge dist all

%.o: %.c %.h utils.h
	$(CC) -c $(CFLAGS) -o $@ $<

all: $(PROG)

$(PROG): $(OBJS)
	$(CC) $(CFLAGS) -o $@ $^ $(LFLAGS)

clean:
	@echo "Limpando sujeira ..."
	@rm -f *~ *.bak

purge:  clean
	@echo "Limpando tudo ..."
	@rm -f $(PROG) $(OBJS) core a.out $(DISTDIR) $(DISTDIR).tgz

dist: purge
	@echo "Gerando arquivo de distribuição ($(DISTDIR).tgz) ..."
	@ln -s . $(DISTDIR)
	@tar -chvzf $(DISTDIR).tgz $(addprefix ./$(DISTDIR)/, $(DISTFILES))
	@rm -f $(DISTDIR)
