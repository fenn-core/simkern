# heat3d Theory

Assuming constant thermal diffusivity, uniform spatial spacing and no internal heat generation,
the governing equation is

$`\frac{\partial T}{\partial t}=\alpha\nabla^2T`$

We discretize for a uniform Cartesian grid, using forward Euler and central differences

$T_p^{n+1}=(1-6r)T_p^n+r\sum_{q\in\mathcal N(p)}T_q^n$

Where $\mathcal N(p)$ denotes the neighboring cells of p, and

$`r=\frac{\alpha\Delta t}{h^2}\leq\frac16`$

Numerical accuracy is $`O(\Delta t+h^2)`$
