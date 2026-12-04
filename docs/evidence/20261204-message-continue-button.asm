
/home/lulika/.local/share/Steam/steamapps/common/UnRealWorld/urw.exe:     file format pei-i386


Disassembly of section .text:

004f5b00 <.text+0xf4b00>:
  4f5b00:	55                   	push   ebp
  4f5b01:	8b ec                	mov    ebp,esp
  4f5b03:	83 ec 1c             	sub    esp,0x1c
  4f5b06:	a1 0c 20 5e 00       	mov    eax,ds:0x5e200c
  4f5b0b:	33 c5                	xor    eax,ebp
  4f5b0d:	89 45 fc             	mov    DWORD PTR [ebp-0x4],eax
  4f5b10:	a1 3c bb 5b 06       	mov    eax,ds:0x65bbb3c
  4f5b15:	53                   	push   ebx
  4f5b16:	8b 1d b4 1c 5c 0a    	mov    ebx,DWORD PTR ds:0xa5c1cb4
  4f5b1c:	56                   	push   esi
  4f5b1d:	33 f6                	xor    esi,esi
  4f5b1f:	89 45 e8             	mov    DWORD PTR [ebp-0x18],eax
  4f5b22:	80 3d f2 f4 18 05 00 	cmp    BYTE PTR ds:0x518f4f2,0x0
  4f5b29:	57                   	push   edi
  4f5b2a:	8b f9                	mov    edi,ecx
  4f5b2c:	8d 56 09             	lea    edx,[esi+0x9]
  4f5b2f:	0f 85 06 01 00 00    	jne    0x4f5c3b
  4f5b35:	39 35 58 f9 59 06    	cmp    DWORD PTR ds:0x659f958,esi
  4f5b3b:	74 18                	je     0x4f5b55
  4f5b3d:	c6 05 e9 e0 b8 04 00 	mov    BYTE PTR ds:0x4b8e0e9,0x0
  4f5b44:	5f                   	pop    edi
  4f5b45:	5e                   	pop    esi
  4f5b46:	5b                   	pop    ebx
  4f5b47:	8b 4d fc             	mov    ecx,DWORD PTR [ebp-0x4]
  4f5b4a:	33 cd                	xor    ecx,ebp
  4f5b4c:	e8 5d 45 09 00       	call   0x58a0ae
  4f5b51:	8b e5                	mov    esp,ebp
  4f5b53:	5d                   	pop    ebp
  4f5b54:	c3                   	ret
  4f5b55:	39 35 c4 6e 5e 00    	cmp    DWORD PTR ds:0x5e6ec4,esi
  4f5b5b:	b8 0e 00 00 00       	mov    eax,0xe
  4f5b60:	8a 0d e9 e0 b8 04    	mov    cl,BYTE PTR ds:0x4b8e0e9
  4f5b66:	0f 28 05 30 d9 5d 00 	movaps xmm0,XMMWORD PTR ds:0x5dd930
  4f5b6d:	0f 45 d0             	cmovne edx,eax
  4f5b70:	0f b6 c1             	movzx  eax,cl
  4f5b73:	0f 11 45 ec          	movups XMMWORD PTR [ebp-0x14],xmm0
  4f5b77:	3b c2                	cmp    eax,edx
  4f5b79:	0f 8e aa 00 00 00    	jle    0x4f5c29
  4f5b7f:	8d 55 ec             	lea    edx,[ebp-0x14]
  4f5b82:	b9 98 9d 5a 00       	mov    ecx,0x5a9d98
  4f5b87:	e8 b4 69 01 00       	call   0x50c540
  4f5b8c:	80 3d e9 e0 b8 04 64 	cmp    BYTE PTR ds:0x4b8e0e9,0x64
  4f5b93:	ba 10 02 00 00       	mov    edx,0x210
  4f5b98:	8d 4a e0             	lea    ecx,[edx-0x20]
  4f5b9b:	75 07                	jne    0x4f5ba4
  4f5b9d:	68 a4 9d 5a 00       	push   0x5a9da4
  4f5ba2:	eb 05                	jmp    0x4f5ba9
  4f5ba4:	68 cc 9d 5a 00       	push   0x5a9dcc
  4f5ba9:	e8 d2 ea 01 00       	call   0x514680
  4f5bae:	c6 05 e9 e0 b8 04 00 	mov    BYTE PTR ds:0x4b8e0e9,0x0
  4f5bb5:	83 c4 04             	add    esp,0x4
  4f5bb8:	8b 55 f0             	mov    edx,DWORD PTR [ebp-0x10]
  4f5bbb:	8b 4d ec             	mov    ecx,DWORD PTR [ebp-0x14]
  4f5bbe:	6a 01                	push   0x1
  4f5bc0:	ff 75 f8             	push   DWORD PTR [ebp-0x8]
  4f5bc3:	ff 75 f4             	push   DWORD PTR [ebp-0xc]
  4f5bc6:	e8 a5 5b 01 00       	call   0x50b770
  4f5bcb:	83 c4 0c             	add    esp,0xc
  4f5bce:	e8 1d e0 fd ff       	call   0x4d3bf0
  4f5bd3:	b9 01 00 00 00       	mov    ecx,0x1
  4f5bd8:	3d 23 04 00 00       	cmp    eax,0x423
  4f5bdd:	75 05                	jne    0x4f5be4
  4f5bdf:	8d 71 01             	lea    esi,[ecx+0x1]
  4f5be2:	eb 06                	jmp    0x4f5bea
  4f5be4:	83 f8 20             	cmp    eax,0x20
  4f5be7:	0f 44 f1             	cmove  esi,ecx
  4f5bea:	83 3d dc e5 34 06 00 	cmp    DWORD PTR ds:0x634e5dc,0x0
  4f5bf1:	0f 45 f1             	cmovne esi,ecx
  4f5bf4:	83 f8 1b             	cmp    eax,0x1b
  4f5bf7:	74 06                	je     0x4f5bff
  4f5bf9:	85 f6                	test   esi,esi
  4f5bfb:	74 bb                	je     0x4f5bb8
  4f5bfd:	eb 0a                	jmp    0x4f5c09
  4f5bff:	c7 05 58 f9 59 06 01 	mov    DWORD PTR ds:0x659f958,0x1
  4f5c06:	00 00 00 
  4f5c09:	b9 98 9d 5a 00       	mov    ecx,0x5a9d98
  4f5c0e:	e8 7d 6a 01 00       	call   0x50c690
  4f5c13:	8b 45 e8             	mov    eax,DWORD PTR [ebp-0x18]
  4f5c16:	89 3d 68 10 61 0a    	mov    DWORD PTR ds:0xa611068,edi
  4f5c1c:	89 1d b4 1c 5c 0a    	mov    DWORD PTR ds:0xa5c1cb4,ebx
  4f5c22:	a3 3c bb 5b 06       	mov    ds:0x65bbb3c,eax
  4f5c27:	eb 08                	jmp    0x4f5c31
  4f5c29:	fe c1                	inc    cl
  4f5c2b:	88 0d e9 e0 b8 04    	mov    BYTE PTR ds:0x4b8e0e9,cl
  4f5c31:	b9 98 9d 5a 00       	mov    ecx,0x5a9d98
  4f5c36:	e8 85 68 01 00       	call   0x50c4c0
  4f5c3b:	8b 4d fc             	mov    ecx,DWORD PTR [ebp-0x4]
  4f5c3e:	5f                   	pop    edi
  4f5c3f:	5e                   	pop    esi
  4f5c40:	33 cd                	xor    ecx,ebp
  4f5c42:	5b                   	pop    ebx
  4f5c43:	e8 66 44 09 00       	call   0x58a0ae
  4f5c48:	8b e5                	mov    esp,ebp
  4f5c4a:	5d                   	pop    ebp
  4f5c4b:	c3                   	ret

/home/lulika/.local/share/Steam/steamapps/common/UnRealWorld/urw.exe:     file format pei-i386

Contents of section .rdata:
 5a9d98 70617573 65736372 00000000 20202020  pausescr....    
 5a9da8 20202050 72657373 205b5350 4143455d     Press [SPACE]
 5a9db8 20746f20 636f6e74 696e7565 20202020   to continue    
 5a9dc8 00000000 2020205b 53504143 455d2066  ....   [SPACE] f
 5a9dd8 6f72206d 6f726520 2d2d205b 4553435d  or more -- [ESC]
 5a9de8 20736b69 70202020 00000000            skip   ....    
