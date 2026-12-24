#include <signal.h>
#include <unistd.h>

volatile sig_atomic_t	g_ack_received = 0;

static void	ack_handler(int sig)
{
	(void)sig;
	g_ack_received = 1;
}

int	ft_atoi(const char *nptr)
{
	int	sign;
	int	num;

	num = 0;
	while ((*nptr >= 9 && *nptr <= 13) || *nptr == 32)
		nptr++;
	sign = 0;
	if (*nptr == '-' || *nptr == '+')
	{
		if (*nptr == '-')
			sign++;
		nptr++;
	}
	while (*nptr >= '0' && *nptr <= '9')
	{
		num *= 10;
		num += (*nptr - 48);
		nptr++;
	}
	if (sign % 2 != 0)
		num = -num;
	return (num);
}

static void send_char(pid_t server_pid, char c)
{
	int i;

	i = 7;
	while (i >= 0)
	{
		if (((c >> i) & 1) == 0)
			kill(server_pid, SIGUSR1);
		else
			kill(server_pid, SIGUSR2);
		usleep(10000);
		i--;
	}
}

int	main(int argc, char *argv[])
{
	pid_t	server_pid;
	char    *msg;
	int		i;
	struct sigaction sa;

	if (argc != 3)
		return (0);
	sa.sa_handler = ack_handler;
	sa.sa_flags = 0;
	sigemptyset(&sa.sa_mask);
	sigaction(SIGUSR2, &sa, NULL);
	server_pid = ft_atoi(argv[1]);
	if (server_pid <= 0)
		return (0);
	if (kill(server_pid, 0) == -1)
        return (1);
	msg = argv[2];
	i = -1;
	while (msg[++i])
		send_char(server_pid, msg[i]);
	send_char(server_pid, '\0');
	while (!g_ack_received)
		pause();
	return (0);
}
