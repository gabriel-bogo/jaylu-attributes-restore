  .section .rodata
  .globl perfil_ini, perfil_fim, pagina_ini, pagina_fim
perfil_ini: .incbin "dados/perfil-inicial.json"
perfil_fim: .byte 0
pagina_ini: .incbin "src/pagina.html"
pagina_fim: .byte 0
  .section .note.GNU-stack,"",%progbits
