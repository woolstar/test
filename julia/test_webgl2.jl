### A Pluto.jl notebook ###
# v0.14.8

using Markdown
using InteractiveUtils

# ╔═╡ e304878c-6755-11eb-1046-5fe72bbce3e0
using JSServe ; Page()

# ╔═╡ edd8bab4-6755-11eb-1709-136bac9f8003
begin
	using Random
	using WGLMakie
	WGLMakie.activate!()
end

# ╔═╡ 3b9c3aa2-6756-11eb-0987-edd8b24407ca
rnd3d(δ)=δ * rand(3) .- (δ/2)

# ╔═╡ 10032888-6756-11eb-3aa6-8338120e1a78
begin
	ϵ= 0.2
	U= vec( [ [i,j,k] for i ∈ -2.:ϵ:2., j ∈ -2:ϵ:2, k ∈ -2:ϵ:2 ] )
	V= [ rnd3d( 1) for i in 1:size(U,1) ]
	p= Point3.(U)
	q= Point3.(V)
	nu_= Node( p )
	
end

# ╔═╡ 7232970c-6759-11eb-3e72-017a82d36311
begin
	scene= Scene()
	meshscatter!( scene, nu_, markersize= 0.02, color=:red )
	
	function update(n)
		L= U
		for step ∈ 1:n
			dv= [ rnd3d( 0.01) for i in 1:size(U,1) ]
			L += dv
			nu_[]= L
			yield()
		end
	end
	@async update(2000)
	scene
end

# ╔═╡ dcc8192e-677d-11eb-355e-b933cf18bffe
nu_[]= U

# ╔═╡ Cell order:
# ╠═e304878c-6755-11eb-1046-5fe72bbce3e0
# ╠═edd8bab4-6755-11eb-1709-136bac9f8003
# ╠═3b9c3aa2-6756-11eb-0987-edd8b24407ca
# ╠═10032888-6756-11eb-3aa6-8338120e1a78
# ╠═7232970c-6759-11eb-3e72-017a82d36311
# ╠═dcc8192e-677d-11eb-355e-b933cf18bffe
