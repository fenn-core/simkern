# heat3d Theory

The governing equation is

$`\frac{\partial T}{\partial t}=\alpha\nabla^2T`$

Assuming constant thermal diffusivity, uniform spatial spacing and no internal heat generation.

We discretize:

$`T_{i,j,k}^{n+1} = (1-6r)T_{i,j,k}^{n}`$  
$`\qquad + r(T_{i-1,j,k}^{n} + T_{i+1,j,k}^{n}`$  
$`\qquad + T_{i,j-1,k}^{n} + T_{i,j+1,k}^{n}`$  
$`\qquad + T_{i,j,k-1}^{n} + T_{i,j,k+1}^{n})`$

With the stability constraint:

$`r=\frac{\alpha\Delta t}{h^2}\leq\frac16`$

Numerical accuracy is $`O(\Delta t+h^2)`$
