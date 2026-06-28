/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   server.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aeldiran <aeldiran@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/11 22:03:55 by aeldiran          #+#    #+#             */
/*   Updated: 2026/04/11 22:22:42 by aeldiran         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minitalk.h"

t_server_data	g_server_data = {0, 0, 0};

void	signal_handler(int sig, siginfo_t *info, void *context)
{
	(void)context;
	if (g_server_data.client_pid != 0
		&& g_server_data.client_pid != info->si_pid)
	{
		g_server_data.current_char = 0;
		g_server_data.bit_index = 0;
	}
	g_server_data.client_pid = info->si_pid;
	if (sig == SIGUSR1)
		g_server_data.current_char |= (1 << g_server_data.bit_index);
	g_server_data.bit_index++;
	if (g_server_data.bit_index == 8)
	{
		if (g_server_data.current_char == '\0')
			ft_putchar_fd('\n', 1);
		else
			ft_putchar_fd((char)g_server_data.current_char, 1);
		g_server_data.current_char = 0;
		g_server_data.bit_index = 0;
	}
	kill(info->si_pid, SIGUSR2);
}

int	main(void)
{
	print_server_pid();
	if (init_server_signals(signal_handler) == -1)
	{
		ft_putstr_fd("Error: sigaction failed\n", 2);
		return (1);
	}
	while (1)
		pause();
	return (0);
}
