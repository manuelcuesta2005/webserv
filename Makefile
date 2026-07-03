# ==============================================================================
#                               CONFIGURACIÓN
# ==============================================================================
NAME        = webserv
CXX         = c++
CXXFLAGS    = -Wall -Wextra -Werror -std=c++98 -Iinclude

RESET       = \033[0m
GREEN       = \033[0;32m
BLUE        = \033[0;34m
YELLOW      = \033[0;33m
CYAN        = \033[0;36m

SRC_DIR     = src
OBJ_DIR     = obj

# ==============================================================================
#                        DETECCIÓN DE ARCHIVOS
# ==============================================================================
SRCS        =   src/main.cpp \
                src/config/ConfigError.cpp \
                src/config/ConfigParser.cpp \
                src/config/ConfigTokenizer.cpp \
                src/config/ConfigTypes.cpp \
                src/config/ConfigValidator.cpp \
                src/config/Token.cpp \
                src/core/HandlerCGI.cpp \
                src/core/Methods.cpp \
                src/core/Monitor.cpp \
                src/core/socket.cpp \
                src/http/HttpRequest.cpp \
                src/http/HttpRequestParser.cpp \
                src/http/HttpResponse.cpp \
                src/router/Router.cpp

OBJS        = $(patsubst $(SRC_DIR)/%.cpp, $(OBJ_DIR)/%.o, $(SRCS))

# ==============================================================================
#                                   REGLAS
# ==============================================================================
all: $(NAME)

$(NAME): $(OBJS)
	@printf "$(CYAN)\r🔗 Enlazando: $(NAME)                          $(RESET)\n"
	@$(CXX) $(CXXFLAGS) -o $@ $^
	@printf "$(GREEN)✅ Webserv listo. Ejecuta: ./$(NAME)$(RESET)\n"

$(OBJ_DIR)/%.o: $(SRC_DIR)/%.cpp
	@mkdir -p $(@D)
	@printf "$(BLUE)\r⚙️  Compilando: $<                             $(RESET)"
	@$(CXX) $(CXXFLAGS) -c $< -o $@

clean:
	@printf "$(YELLOW)\r🧹 Limpiando objetos...                        $(RESET)\n"
	@rm -rf $(OBJ_DIR)

fclean: clean
	@printf "$(YELLOW)\r🗑️  Eliminando ejecutable...                   $(RESET)\n"
	@rm -f $(NAME)
	@printf "$(GREEN)✅ Limpieza completa.$(RESET)\n"

re:
	$(MAKE) fclean
	$(MAKE) all

.PHONY: all clean fclean re