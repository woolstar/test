### A Pluto.jl notebook ###
# v0.14.0

using Markdown
using InteractiveUtils

# ╔═╡ ecbd52bc-95ed-11eb-32aa-49b6dfa3b1b0
begin
	using Compose
end

# ╔═╡ 7b7e3048-b647-4937-b8cf-8f787f6e171c
let
	set_default_graphic_size(4cm, 4cm)
	item= compose(compose(context(), rectangle()), fill("tomato"))
end

# ╔═╡ 4a15b3f3-3991-43cf-85d8-25e48be4ff8a
let
	item= compose(context(),
		(context(), circle(), fill("bisque")),
		(context(), rectangle(), fill("tomato")))
end

# ╔═╡ 1e03df2d-0572-47db-b944-3a1cb278f3cc
begin
	α= (30 - 90 ) * π / 180 ;
	pt1= [ 20 * cos(α), -20 * sin(α) ]
	β= α + (-40 * π / 180 ) ;
	pt2= [ 20 * cos(β), -20 * sin(β) ] + pt1
end

# ╔═╡ 36876f50-501c-49a0-bd25-581a33987d32
let
	item= compose( context( units= UnitBox( 0, 0, 50, 50 )),
			(context(), fill("blue"),
			circle( pt1..., 2 ),
			circle( pt2..., 2 )),
			(context(), stroke("green"), linewidth(1mm),
			line( [[(0,0), pt1, pt2]] )
			)
		)
end

# ╔═╡ Cell order:
# ╠═ecbd52bc-95ed-11eb-32aa-49b6dfa3b1b0
# ╠═7b7e3048-b647-4937-b8cf-8f787f6e171c
# ╠═4a15b3f3-3991-43cf-85d8-25e48be4ff8a
# ╠═1e03df2d-0572-47db-b944-3a1cb278f3cc
# ╠═36876f50-501c-49a0-bd25-581a33987d32
