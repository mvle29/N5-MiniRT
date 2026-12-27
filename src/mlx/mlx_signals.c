/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   mlx_signals.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: marvin <marvin@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/10 17:59:26 by marvin            #+#    #+#             */
/*   Updated: 2026/12/25 20:38:59 by grivault         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <stdio.h>
#include "fn_end.h"
#include "fn_render.h"
#include "fn_mlx.h"

static void	print_selected(t_engine *eng)
{
	t_object	*obj;
	t_light		*l;
	char		*name;

	if (!eng->sel_obj && !eng->sel_light)
		printf("Selected: CAMERA\n");
	else if (eng->sel_light)
	{
		l = (t_light *)eng->sel_light->content;
		printf("Selected: LIGHT (%.1f, %.1f, %.1f)\n",
			l->origin.x, l->origin.y, l->origin.z);
	}
	else
	{
		obj = (t_object *)eng->sel_obj->content;
		name = "CYLINDER";
		if (obj->shape.type == SPHERE)
			name = "SPHERE";
		else if (obj->shape.type == PLANE)
			name = "PLANE";
		printf("Selected: %s (%.1f, %.1f, %.1f)\n",
			name, obj->origin.x, obj->origin.y, obj->origin.z);
	}
}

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
	print_selected(eng);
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
		return (print_selected(eng), 0);
	}
	if (translate_selected(eng, keycode)
		|| rotate_selected(eng, keycode)
		|| resize_selected(eng, keycode))
		eng->needs_render = 1;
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

/*

int	key_hook(int keycode, void *data)
{
	t_engine	*engine;

	engine = (t_engine*)data;
	if (keycode == XK_Escape)
		exit_program(engine);
	//engine->selection.type_hooks_vt[engine->selection.mode];
	return (0);
}

comment choisir sur quel axe notre objet ou cam bouge ?

par default un objet ou la cam bouge par rapport a la cam. z va correspondre au fwd de la cam q a la gauche de la cam etc...
pave numerique pour changer l axe ? cet axe correpond au 1, le 2 peut correpondre au "vrai" axe, le 3 a l axe d un objet ? idk

void	mlx_signals(t_engine *data)
{
	mlx_hook(data->mlx.win, DestroyNotify, ButtonPressMask, exit_program, data);
	mlx_key_hook(data->mlx.win, key_hook, data);
	mlx_loop_hook(data->mlx.mlx, mlx_render, data);
}

*/
