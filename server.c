#include <unistd.h>
#include <signal.h>
#include <stdlib.h>
#include "../printf/ft_printf.h"

int	ft_strlen(const char *s)
{
	int	i;

	i = 0;
	while (s[i] != '\0')
		i++;
	return (i);
}

static char	*add_char(char *str, char c)
{
	char	*new_str;
	int		len;
	int		i;

	if (!str)
		len = 0;
	else
		len = ft_strlen(str);
	new_str = malloc(len + 2);
	if (!new_str)
		return (NULL);
	i = 0;
	while (i < len)
	{
		new_str[i] = str[i];
		i++;
	}
	new_str[i] = c;
	new_str[i + 1] = '\0';
	if (str)
		free(str);
	return (new_str);
}

static void	process_complete_char(char **str, unsigned char c, pid_t pid)
{
	if (c == '\0')
	{
		if (*str)
			write(1, *str, ft_strlen(*str));
		if (*str)
		{
			free(*str);
			*str = NULL;
		}
		kill(pid, SIGUSR2);
	}
	else
		*str = add_char(*str, c);
}

static void	handler(int sig, siginfo_t *info, void *non)
{
	static pid_t			client_pid = 0;
	static char				*str = NULL;
	static unsigned char	current_char = 0;
	static int				bit_pos = 7;

	(void)non;
	if (!client_pid)
		client_pid = info->si_pid;
	if (sig == SIGUSR2)
		current_char |= (1 << bit_pos);
	bit_pos--;
	if (bit_pos < 0)
	{
		process_complete_char(&str, current_char, client_pid);
		if (current_char == '\0')
			client_pid = 0;
		current_char = 0;
		bit_pos = 7;
	}
}

int	main(void)
{
	struct sigaction sa;

	ft_printf("Server PID: %d\n",getpid());
	sa.sa_sigaction = handler;
	sigemptyset(&sa.sa_mask);
	sigaddset(&sa.sa_mask, SIGUSR1);
	sigaddset(&sa.sa_mask, SIGUSR2);
	sa.sa_flags = SA_SIGINFO;

	sigaction(SIGUSR1, &sa, NULL);
	sigaction(SIGUSR2, &sa, NULL);
	while (1)
	{
		pause();
	}
	
	return (0);	
}