/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   mlx_signals.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: marvin <marvin@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/10 17:59:26 by marvin            #+#    #+#             */
/*   Updated: 2026/10/10 17:59:26 by marvin           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "fn_end.h"
#include "fn_render.h"
#include "fn_mlx.h"

int	key_hook(int keycode, void *data)
{
	t_engine	*engine;

	engine = (t_engine*)data;
	if (keycode == XK_Escape)
		exit_program(engine);
	engine->selection.type_hooks_vt[engine->selection.mode];
	/*
	if (keycode == XK_c || keycode == XK_o || keycode == XK_l || keycode == XK_entry)
		upd_mode(keycode);
	else if (keycode == XK_tab)
		iterate_list();
	if (keycode == XK_z || keycode == XK_w)
		move_fwd(data);
	if (keycode == XK_a || keycode == XK_q)
		move_left(data);
	if (keycode == XK_d)
		move_right(data);
	if (keycode == XK_s)
		move_back(data);
	if (keycode == XK_space)
		move_up(data);
	if (keycode == XK_Shift_L)
		move_down(data);*/
	return (0);
}

/*
comment choisir sur quel axe notre objet ou cam bouge ?

par default un objet ou la cam bouge par rapport a la cam. z va correspondre au fwd de la cam q a la gauche de la cam etc...
pave numerique pour changer l axe ? cet axe correpond au 1, le 2 peut correpondre au "vrai" axe, le 3 a l axe d un objet ? idk

*/

void	mlx_signals(t_engine *data)
{
	mlx_hook(data->mlx.win, DestroyNotify, ButtonPressMask, exit_program, data);
	mlx_key_hook(data->mlx.win, key_hook, data);
	mlx_loop_hook(data->mlx.mlx, mlx_render, data);
}
