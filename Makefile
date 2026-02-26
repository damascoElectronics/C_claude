## Makefile raíz — C Programming: A Modern Approach
## Compila todos los capítulos o uno específico
##
## Uso:
##   make              → compila todos los capítulos
##   make cap=05       → compila solo el chapter05_selection
##   make clean        → limpia todos los binarios
##   make clean cap=05 → limpia solo el chapter05_selection

CHAPTERS = \
	chapter01_introduccion \
	chapter02_fundamentos \
	chapter03_input_output \
	chapter04_expressions \
	chapter05_selection \
	chapter06_loops \
	chapter07_basic_types \
	chapter08_arrays \
	chapter09_functions \
	chapter10_program_organization \
	chapter11_pointers \
	chapter12_pointers_arrays \
	chapter13_strings \
	chapter14_preprocessor \
	chapter15_large_programs \
	chapter16_structures \
	chapter17_advanced_pointers \
	chapter18_declarations \
	chapter19_program_design \
	chapter20_low_level \
	chapter21_standard_library \
	chapter22_io \
	chapter23_numeric_char \
	chapter24_error_handling \
	chapter25_international \
	chapter26_misc_library \
	chapter27_c99_math

# Si se pasa cap=XX, filtra el directorio correspondiente
ifdef cap
TARGET_DIRS = $(filter chapter$(cap)%, $(CHAPTERS))
else
TARGET_DIRS = $(CHAPTERS)
endif

.PHONY: all clean $(CHAPTERS)

all:
	@for dir in $(TARGET_DIRS); do \
		echo ""; \
		echo "=== $$dir ==="; \
		$(MAKE) -C $$dir/src --no-print-directory || true; \
	done
	@echo ""
	@echo "Compilación completada."

clean:
	@for dir in $(TARGET_DIRS); do \
		$(MAKE) -C $$dir/src clean --no-print-directory 2>/dev/null || true; \
	done
	@echo "Limpieza completada."
