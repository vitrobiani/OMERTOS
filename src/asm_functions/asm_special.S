.syntax unified
.cpu cortex-m4
.thumb

.section .text

.global get_msp
.type   get_msp, %function
get_msp:
    MRS   R0, MSP
    BX    LR
.size   get_msp, .-get_msp


.global get_psp
.type   get_psp, %function
get_psp:
    MRS   R0, PSP
    BX    LR
.size   get_psp, .-get_psp


.global get_control
.type   get_control, %function
get_control:
    MRS   R0, CONTROL
    BX    LR
.size   get_control, .-get_control


.global get_ipsr
.type   get_ipsr, %function
get_ipsr:
    MRS   R0, IPSR
    BX    LR
.size   get_ipsr, .-get_ipsr

