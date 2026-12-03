/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   obj_keycodes.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: marvin <marvin@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/01 00:43:33 by marvin            #+#    #+#             */
/*   Updated: 2026/12/01 00:43:33 by marvin           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "selection.h"

int	obj_hook(int keycode, t_engine *engine)
{
	/*if (keycode == wasd || keycode == space ou shift)
		move_obj(engine, keycode);
	else if (keycode == c)
		change_mode(CAM_MODE);
	else if (keycode == l)
		change_mode(LIGHT_MODE);
	else if (keycode == arrows) (rotation)
		engine->selection.type_hooks_vt[((t_object*)(engine->selection.selection))->shape.type](keycode, engine);
		// car rotation demande changement en f du type de shape. aucun changmeent au niveau l obj
		// (pas comme move par ex qui bouge juste l origin)
	else if (keycode == )
		change_color_obj;
	else if (keycode == + -) (resize)
		engine->selection.type_hooks_vt[((t_object*)(engine->selection.selection))->shape.type](keycode, engine);
	else if (keycode == tab)
		iterate_selection(engine->selection.selection); (void *selection est un ptr sur le node de list pr obj et light)
	*/
}
