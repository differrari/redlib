#pragma once

.macro func name:req, global=1
    .if \global
        .global \name
    .endif
    .type \name, %function
\name:
.endm

.macro endfunc name:req
    .size \name, .-\name
.endm
