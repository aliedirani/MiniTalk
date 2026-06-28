/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   server_bonus.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aeldiran <aeldiran@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/11 22:03:43 by aeldiran          #+#    #+#             */
/*   Updated: 2026/04/11 22:22:44 by aeldiran         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minitalk.h"

t_utf8_data	g_utf8_data = {{0}, 0, 0, 0, 0};

static void	update_client(siginfo_t *info)
{
	if (g_utf8_data.client_pid != 0 && g_utf8_data.client_pid != info->si_pid)
		reset_utf8_data(&g_utf8_data);
	g_utf8_data.client_pid = info->si_pid;
}

static void	store_bit(int sig)
{
	if (sig == SIGUSR1)
		g_utf8_data.buf[g_utf8_data.byte_index] |= (1 << g_utf8_data.bit_index);
	g_utf8_data.bit_index++;
}

void	signal_handler(int sig, siginfo_t *info, void *context)
{
	(void)context;
	update_client(info);
	store_bit(sig);
	if (g_utf8_data.bit_index == 8)
		process_utf8_byte(&g_utf8_data);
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
