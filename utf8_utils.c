/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utf8_utils.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aeldiran <aeldiran@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/11 22:05:27 by aeldiran          #+#    #+#             */
/*   Updated: 2026/04/11 22:22:38 by aeldiran         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minitalk.h"

int	get_utf8_len(unsigned char first_byte)
{
	if ((first_byte & 0x80) == 0)
		return (1);
	if ((first_byte & 0xE0) == 0xC0)
		return (2);
	if ((first_byte & 0xF0) == 0xE0)
		return (3);
	if ((first_byte & 0xF8) == 0xF0)
		return (4);
	return (1);
}

void	reset_utf8_data(t_utf8_data *data)
{
	data->buf[0] = 0;
	data->buf[1] = 0;
	data->buf[2] = 0;
	data->buf[3] = 0;
	data->bit_index = 0;
	data->byte_index = 0;
	data->bytes_expected = 0;
}

void	process_utf8_byte(t_utf8_data *data)
{
	unsigned char	current_byte;

	current_byte = data->buf[data->byte_index];
	data->bit_index = 0;
	if (current_byte == '\0')
	{
		ft_putchar_fd('\n', 1);
		reset_utf8_data(data);
		return ;
	}
	if (data->byte_index == 0)
		data->bytes_expected = get_utf8_len(current_byte);
	data->byte_index++;
	if (data->byte_index == data->bytes_expected)
	{
		write(1, data->buf, data->bytes_expected);
		reset_utf8_data(data);
		return ;
	}
	data->buf[data->byte_index] = 0;
}
