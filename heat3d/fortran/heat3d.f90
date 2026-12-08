module heat3d_globals

    use iso_c_binding
    implicit none

    interface
        subroutine heat3d_swap() bind(c, name="heat3d_swap")
        end subroutine heat3d_swap
    end interface

    type(c_ptr), bind(C, name="current")   :: current
    type(c_ptr), bind(C, name="next")      :: next

    integer(c_size_t), bind(C, name="nx")  :: nx
    integer(c_size_t), bind(C, name="ny")  :: ny
    integer(c_size_t), bind(C, name="nz")  :: nz

end module heat3d_globals


subroutine heat3d_fortran(r) bind(C, name="heat3d_fortran")

    use, intrinsic :: iso_c_binding
    use heat3d_globals
    implicit none

    real(c_double), value, intent(in)  :: r
    real(c_double), pointer            :: current_temp(:, :, :)
    real(c_double), pointer            :: next_temp(:, :, :)

    integer(c_size_t)  :: i, j, k
    real(c_double)     :: center_w

    center_w = 1.0_c_double - 6.0_c_double * r

    call c_f_pointer(current, current_temp, [nx, ny, nz])
    call c_f_pointer(next, next_temp, [nx, ny, nz])

    do k = 2, nz - 1
        do j = 2, ny - 1
            do i = 2, nx - 1

                next_temp(i, j, k) = center_w * current_temp(i, j, k) + r * &
                        (current_temp(i - 1, j, k)   &
                        + current_temp(i + 1, j, k)  &
                        + current_temp(i, j - 1, k)  &
                        + current_temp(i, j + 1, k)  &
                        + current_temp(i, j, k - 1)  &
                        + current_temp(i, j, k + 1))
            end do
        end do
    end do

    call heat3d_swap

end subroutine heat3d_fortran