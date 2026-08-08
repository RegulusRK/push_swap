/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rafcrist <rafcrist@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/07/16 12:38:48 by adrianda          #+#    #+#             */
/*   Updated: 2026/08/08 17:35:32 by rafcrist         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

int	main(int argc, char **argv)
{
	t_push_swap push_swap;
	if (argc < 2)
		return (0);
	
	init_push_swap(&push_swap);
	if (!parse_arguments(argc, argv, &push_swap))
		return (handle_error(&push_swap));
	push_swap.disorder = compute_disorder(push_swap.stack_a);
	dispatch_strategy(&push_swap);
	if (push_swap.bench == 1)
		benchmark(&push_swap);
	cleanup_push_swap(&push_swap);
	return (0);
}
