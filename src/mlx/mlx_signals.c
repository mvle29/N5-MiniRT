/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   mlx_signals.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: marvin <marvin@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/10 17:59:26 by marvin            #+#    #+#             */
/*   Updated: 2026/12/31 16:42:44 by grivault         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <stddef.h>
#include "fn_end.h"
#include "fn_render.h"
#include "fn_mlx.h"

static void	cycle_selection(t_engine *eng)
{
	if (!eng->sel_obj && !eng->sel_light)
	{
		if (eng->scene.obj_lst && *(eng->scene.obj_lst))
			eng->sel_obj = *(eng->scene.obj_lst);
		else if (eng->scene.light_lst && *(eng->scene.light_lst))
			eng->sel_light = *(eng->scene.light_lst);
	}
	else if (eng->sel_obj)
	{
		eng->sel_obj = eng->sel_obj->next;
		if (!eng->sel_obj && eng->scene.light_lst)
			eng->sel_light = *(eng->scene.light_lst);
	}
	else if (eng->sel_light)
		eng->sel_light = eng->sel_light->next;
	print_state(eng, "Selected:");
}

int	key_hook(int keycode, void *data)
{
	t_engine	*eng;

	eng = (t_engine *)data;
	if (keycode == XK_Escape)
		exit_program(eng);
	if (keycode == XK_Tab)
		return (cycle_selection(eng), 0);
	if (keycode == XK_c)
	{
		eng->sel_obj = NULL;
		eng->sel_light = NULL;
		return (print_state(eng, "Selected:"), 0);
	}
	if (translate_selected(eng, keycode)
		|| rotate_selected(eng, keycode)
		|| resize_selected(eng, keycode))
	{
		eng->needs_render = 1;
		print_state(eng, "Modified to:");
	}
	return (0);
}

int	expose_hook(void *data)
{
	t_engine	*eng;

	eng = (t_engine *)data;
	mlx_put_image_to_window(eng->mlx.mlx, eng->mlx.win, eng->cur.img, 0, 0);
	return (0);
}

void	mlx_signals(t_engine *data)
{
	mlx_hook(data->mlx.win, DestroyNotify, StructureNotifyMask,
		exit_program, data);
	mlx_hook(data->mlx.win, KeyPress, KeyPressMask, key_hook, data);
	mlx_hook(data->mlx.win, Expose, ExposureMask, expose_hook, data);
	mlx_loop_hook(data->mlx.mlx, mlx_render, data);
}
