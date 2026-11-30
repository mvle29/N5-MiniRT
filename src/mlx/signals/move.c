/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   move.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: marvin <marvin@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/26 11:20:06 by marvin            #+#    #+#             */
/*   Updated: 2026/11/26 11:20:06 by marvin           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "fn_mlx.h"

void	*upd_mode(t_engine *engine, int mode)
{
	if (mode != engine->selection.mode)
	{
		engine->selection.selection = NULL;
		iterate_list(&(engine->scene), &(engine->selection), mode);
	}
	engine->selection.mode = mode;
	printf();
}

void	*iterate_list(t_scene *scene, t_selection *selection, int mode)
{
	if (mode == CAM_M)
		selection->selection = (void*)(&(scene->cam));
	else if (mode == OBJ_M)
	{
		if (selection->selection != NULL)
			selection->selection = (void*)(((t_list*)(selection->selection))->next);
		if (selection->selection == NULL)
			selection->selection = (void*)(*(scene->obj_lst));
	}
	else if (mode == LIGHT_M)
	{
		if (selection->selectionn != NULL)
			selection->selection = (void*)(((t_list*)(selection->selection))->next);
		if (selection->selection == NULL)
			selection->selection = (void*)(*(scene->light_lst));
	}
}

void	move_fwd()
{
	get_selection()

}
/*
	quelles operation on peut faire sur un objet de selection ?
	-ca depend de l objet !
	- dans tous les cas move

	besoin :
		de constantes pour savoir quel besoin est exprime ? Par ex :
			display = 1;
			move = 2
			change color = 3
			etc.....

	- donc : un typedef selection, avec
		une fonction display options;
		la-dite selection,
		une fonction qui applique l option (en fait : cache d autres fonctions !)
			-> retourne 0 si l option existe + tt se passe bien
			sinon erreur.
*/
