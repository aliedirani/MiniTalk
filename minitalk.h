/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   minitalk.h                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aeldiran <aeldiran@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/11 22:05:45 by aeldiran          #+#    #+#             */
/*   Updated: 2026/04/11 22:22:49 by aeldiran         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef MINITALK_H
# define MINITALK_H

# include <signal.h>
# include <stdlib.h>
# include <unistd.h>

typedef struct s_server_data
{
	unsigned char	current_char;
	int				bit_index;
	pid_t			client_pid;
}	t_server_data;

typedef struct s_utf8_data
{
	unsigned char	buf[4];
	int				bit_index;
	int				byte_index;
	int				bytes_expected;
	pid_t			client_pid;
}	t_utf8_data;

void	ft_putchar_fd(char c, int fd);
void	ft_putstr_fd(char *s, int fd);
void	ft_putnbr_fd(int n, int fd);
int		ft_atoi(const char *str);
int		init_ack_signal(void (*handler)(int));
int		init_server_signals(void (*handler)(int, siginfo_t *, void *));
void	print_server_pid(void);
int		get_utf8_len(unsigned char first_byte);
void	reset_utf8_data(t_utf8_data *data);
void	process_utf8_byte(t_utf8_data *data);

#endif
