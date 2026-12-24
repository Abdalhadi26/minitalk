CC = cc
CFLAGS = -Wall -Wextra -Werror
PRINTF_DIR = printf
PRINTF = $(PRINTF_DIR)/libftprintf.a

all : server client

server : server.o $(PRINTF)
	${CC} ${CFLAGS} server.o -Lprintf -lftprintf -o server

client : client.o $(PRINTF)
	${CC} ${CFLAGS} client.o -Lprintf -lftprintf -o client

server.o: server.c
	$(CC) $(CFLAGS) -c server.c -o server.o

client.o: client.c
	$(CC) $(CFLAGS) -c client.c -o client.o

$(PRINTF) :
	@make -C $(PRINTF_DIR)

clean:
	make clean -C $(PRINTF_DIR)
	rm client.o server.o

fclean : clean
	@rm -f server client
	@make -C $(PRINTF_DIR) fclean

re : fclean all

.PHONY : all clean fclean re