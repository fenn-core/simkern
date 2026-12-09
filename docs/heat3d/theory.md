# heat3d Theory


## Derivation 

For a stationary, incompressible medium without internal heat generation, we formulate the thermal energy conservation equation:

```math
\rho c_{p}\frac{\partial T}{\partial t}=-\nabla \cdot \mathbf{q}
```

where $\rho$  denotes the density, $c_{p}$ the specific heat capacity, and $\mathbf{q}$ the heat flux vector. This equation follows directly from the first law of thermodynamics applied to an arbitrary control volume: any net thermal energy entering the volume across its boundaries $-\nabla \cdot \mathbf{q}$ must equal the rate at which internal thermal energy accumulates within it $\rho c_p \frac{\partial T}{\partial t}$.

Combining our equation with Fourier's law for an isotropic conductor $\mathbf{q}=-k\nabla T$, we acquire the governing equation

```math 
\boxed{\frac{\partial T}{\partial t}=\alpha\nabla^2T}
```
Where $\alpha$ denotes the thermal diffusivity

```math
\alpha=\frac{k}{\rho c_p}
```

and $\nabla^2T$ denotes the Cartesian Laplacian

```math
\nabla^2T=
\frac{\partial^2T}{\partial x^2}
+\frac{\partial^2T}{\partial y^2}
+\frac{\partial^2T}{\partial z^2}
```

To to numerically solve, we discretize with forward Euler in time

```math 
\frac{\partial T}{\partial t}
\approx \frac{T_{i,j,k}^{n+1}-T_{i,j,k}^n}{\Delta t}
```

Second-order central difference in x

```math
\frac{\partial^2T}{\partial x^2}
\approx
\frac{T_{i-1,j,k}^n-2T_{i,j,k}^n+T_{i+1,j,k}^n}{h^2}
```

Analogous expressions hold for y and z. 

Thus we acquire the seven point stencil

```math
\boxed{
\begin{aligned}
T_{i,j,k}^{n+1}
={}&(1-6r)T_{i,j,k}^n\\
&+r\big(
T_{i-1,j,k}^n+T_{i+1,j,k}^n\\
&\qquad+T_{i,j-1,k}^n+T_{i,j+1,k}^n\\
&\qquad+T_{i,j,k-1}^n+T_{i,j,k+1}^n
\big).
\end{aligned}
}
```


With the diffusion number 

```math 
r=\frac{\alpha\Delta t}{h^2}

```

```math
r=\frac{\alpha\Delta t}{h^2}\leq\frac16
```

and local truncation error

```math
\mathcal O(\Delta t+h^2)
```

## Numerical Stability 

As can be seen,  the stencil weights sum to unity:

```math
(1-6r)+6r=1
```
 
So when $0 \le r\le 1/6$, the update is a convex combination of the center and its six neighbors, satisfying a local discrete maximum principle.

This corresponds to the physically sensible behavior that diffusion does not generate new temperature extrema in the interior.

Thus our three-dimensional explicit stability restriction is 

```math
\boxed{0\le r\le\frac16}
```

Note that stability is not equivalent to accuracy.
