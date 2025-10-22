/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   keypress.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rodantec <rodantec@student.s19.be>         +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/22 10:25:11 by rodantec          #+#    #+#             */
/*   Updated: 2025/10/22 10:25:12 by rodantec         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

int	handle_key_press(int keysym, t_data *data)
{
	if (keysym == ESC_KEY)
	{
		printf("ESC key pressed. Closing window.\n");
		handle_close(data);
	}
	else if (keysym == KEY_Z)
		data->keys.w_pressed = 1;
	else if (keysym == KEY_S)
		data->keys.s_pressed = 1;
	else if (keysym == KEY_D)
		data->keys.a_pressed = 1;
	else if (keysym == KEY_Q)
		data->keys.d_pressed = 1;
	else if (keysym == KEY_LEFT)
		data->keys.left_pressed = 1;
	else if (keysym == KEY_RIGHT)
		data->keys.right_pressed = 1;
	return (0);
}
int	handle_key_release(int keysym, t_data *data)
{
	if (keysym == KEY_Z)
		data->keys.w_pressed = 0;
	else if (keysym == KEY_S)
		data->keys.s_pressed = 0;
	else if (keysym == KEY_D)
		data->keys.a_pressed = 0;
	else if (keysym == KEY_Q)
		data->keys.d_pressed = 0;
	else if (keysym == KEY_LEFT)
		data->keys.left_pressed = 0;
	else if (keysym == KEY_RIGHT)
		data->keys.right_pressed = 0;
	return (0);
}
int	handle_close(t_data *data)
{
	printf("Window close event, closing window.\n");
	free_all(data);
	exit(0);
}