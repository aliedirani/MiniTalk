/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   client_bonus.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aeldiran <aeldiran@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/11 22:30:00 by user              #+#    #+#             */
/*   Updated: 2026/04/11 22:22:57 by aeldiran         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minitalk.h"

volatile sig_atomic_t	g_ack_received = 0;

void	ack_handler(int sig)
{
	(void)sig;
	g_ack_received = 1;
}

void	send_bit(int pid, int bit)
{
	if (bit)
	{
		if (kill(pid, SIGUSR1) == -1)
		{
			ft_putstr_fd("Error: kill failed\n", 2);
			exit(EXIT_FAILURE);
		}
	}
	else
	{
		if (kill(pid, SIGUSR2) == -1)
		{
			ft_putstr_fd("Error: kill failed\n", 2);
			exit(EXIT_FAILURE);
		}
	}
	while (!g_ack_received)
		pause();
	g_ack_received = 0;
}

void	send_byte(int pid, unsigned char byte)
{
	int	bit_index;

	bit_index = 0;
	while (bit_index < 8)
	{
		send_bit(pid, (byte >> bit_index) & 1);
		bit_index++;
	}
}

void	send_string(int pid, char *str)
{
	while (*str)
		send_byte(pid, (unsigned char)*str++);
	send_byte(pid, '\0');
}

int	main(int argc, char **argv)
{
	int	server_pid;

	if (argc != 3)
	{
		ft_putstr_fd("Usage: ./client_bonus <server_pid> <string>\n", 2);
		return (1);
	}
	server_pid = ft_atoi(argv[1]);
	if (server_pid <= 0)
	{
		ft_putstr_fd("Error: invalid PID\n", 2);
		return (1);
	}
	if (init_ack_signal(ack_handler) == -1)
	{
		ft_putstr_fd("Error: sigaction failed\n", 2);
		return (1);
	}
	send_string(server_pid, argv[2]);
	ft_putstr_fd("Message sent successfully!\n", 1);
	return (0);
}
