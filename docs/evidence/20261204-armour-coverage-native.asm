
/home/lulika/.local/share/Steam/steamapps/common/UnRealWorld/urw.exe:     file format pei-i386


Disassembly of section .text:

004fc650 <.text+0xfb650>:
  4fc650:	56                   	push   esi
  4fc651:	8b c2                	mov    eax,edx
  4fc653:	8b f1                	mov    esi,ecx
  4fc655:	57                   	push   edi
  4fc656:	8b 3d 5c ba 5b 06    	mov    edi,DWORD PTR ds:0x65bba5c
  4fc65c:	33 d2                	xor    edx,edx
  4fc65e:	6a 00                	push   0x0
  4fc660:	8b c8                	mov    ecx,eax
  4fc662:	c7 05 5c ba 5b 06 01 	mov    DWORD PTR ds:0x65bba5c,0x1
  4fc669:	00 00 00 
  4fc66c:	e8 0f 63 01 00       	call   0x512980
  4fc671:	83 c4 04             	add    esp,0x4
  4fc674:	8b ce                	mov    ecx,esi
  4fc676:	e8 05 c9 ff ff       	call   0x4f8f80
  4fc67b:	6a 5a                	push   0x5a
  4fc67d:	ba 3a 02 00 00       	mov    edx,0x23a
  4fc682:	b9 a0 a7 5a 00       	mov    ecx,0x5aa7a0
  4fc687:	e8 f4 62 01 00       	call   0x512980
  4fc68c:	83 c4 04             	add    esp,0x4
  4fc68f:	89 3d 5c ba 5b 06    	mov    DWORD PTR ds:0x65bba5c,edi
  4fc695:	85 ff                	test   edi,edi
  4fc697:	75 41                	jne    0x4fc6da
  4fc699:	e8 f2 e8 00 00       	call   0x50af90
  4fc69e:	39 3d d8 bc 5b 06    	cmp    DWORD PTR ds:0x65bbcd8,edi
  4fc6a4:	74 17                	je     0x4fc6bd
  4fc6a6:	e8 95 39 01 00       	call   0x510040
  4fc6ab:	a1 d8 bc 5b 06       	mov    eax,ds:0x65bbcd8
  4fc6b0:	33 c9                	xor    ecx,ecx
  4fc6b2:	83 f8 02             	cmp    eax,0x2
  4fc6b5:	0f 44 c1             	cmove  eax,ecx
  4fc6b8:	a3 d8 bc 5b 06       	mov    ds:0x65bbcd8,eax
  4fc6bd:	e8 fe ec 00 00       	call   0x50b3c0
  4fc6c2:	83 3d 54 1c 5c 0a 00 	cmp    DWORD PTR ds:0xa5c1c54,0x0
  4fc6c9:	75 0f                	jne    0x4fc6da
  4fc6cb:	ff 35 cc 10 61 0a    	push   DWORD PTR ds:0xa6110cc
  4fc6d1:	ff 15 7c c2 58 00    	call   DWORD PTR ds:0x58c27c
  4fc6d7:	83 c4 04             	add    esp,0x4
  4fc6da:	5f                   	pop    edi
  4fc6db:	5e                   	pop    esi
  4fc6dc:	c3                   	ret
  4fc6dd:	cc                   	int3
  4fc6de:	cc                   	int3
  4fc6df:	cc                   	int3
  4fc6e0:	55                   	push   ebp
  4fc6e1:	8b ec                	mov    ebp,esp
  4fc6e3:	83 e4 f8             	and    esp,0xfffffff8
  4fc6e6:	83 ec 1c             	sub    esp,0x1c
  4fc6e9:	a1 0c 20 5e 00       	mov    eax,ds:0x5e200c
  4fc6ee:	33 c4                	xor    eax,esp
  4fc6f0:	89 44 24 18          	mov    DWORD PTR [esp+0x18],eax
  4fc6f4:	53                   	push   ebx
  4fc6f5:	56                   	push   esi
  4fc6f6:	57                   	push   edi
  4fc6f7:	51                   	push   ecx
  4fc6f8:	ba d4 a8 5a 00       	mov    edx,0x5aa8d4
  4fc6fd:	c7 44 24 10 ac a7 5a 	mov    DWORD PTR [esp+0x10],0x5aa7ac
  4fc704:	00 
  4fc705:	b9 e4 a8 5a 00       	mov    ecx,0x5aa8e4
  4fc70a:	c7 44 24 14 e4 a7 5a 	mov    DWORD PTR [esp+0x14],0x5aa7e4
  4fc711:	00 
  4fc712:	c7 44 24 18 18 a8 5a 	mov    DWORD PTR [esp+0x18],0x5aa818
  4fc719:	00 
  4fc71a:	c7 44 24 1c 50 a8 5a 	mov    DWORD PTR [esp+0x1c],0x5aa850
  4fc721:	00 
  4fc722:	c7 44 24 20 84 a8 5a 	mov    DWORD PTR [esp+0x20],0x5aa884
  4fc729:	00 
  4fc72a:	c7 44 24 24 bc a8 5a 	mov    DWORD PTR [esp+0x24],0x5aa8bc
  4fc731:	00 
  4fc732:	e8 19 ff ff ff       	call   0x4fc650
  4fc737:	a1 10 bb 5b 06       	mov    eax,ds:0x65bbb10
  4fc73c:	83 c4 04             	add    esp,0x4
  4fc73f:	8b 1d f8 c1 58 00    	mov    ebx,DWORD PTR ds:0x58c1f8
  4fc745:	6a 54                	push   0x54
  4fc747:	68 fc 00 00 00       	push   0xfc
  4fc74c:	68 fc 00 00 00       	push   0xfc
  4fc751:	ff 70 04             	push   DWORD PTR [eax+0x4]
  4fc754:	ff d3                	call   ebx
  4fc756:	83 c4 0c             	add    esp,0xc
  4fc759:	ba 1e 00 00 00       	mov    edx,0x1e
  4fc75e:	6a 0f                	push   0xf
  4fc760:	68 cc 01 00 00       	push   0x1cc
  4fc765:	8d 4a ec             	lea    ecx,[edx-0x14]
  4fc768:	e8 13 4d 01 00       	call   0x511480
  4fc76d:	a1 10 bb 5b 06       	mov    eax,ds:0x65bbb10
  4fc772:	83 c4 0c             	add    esp,0xc
  4fc775:	68 de 00 00 00       	push   0xde
  4fc77a:	68 c4 00 00 00       	push   0xc4
  4fc77f:	68 b0 00 00 00       	push   0xb0
  4fc784:	ff 70 04             	push   DWORD PTR [eax+0x4]
  4fc787:	ff d3                	call   ebx
  4fc789:	ba 22 00 00 00       	mov    edx,0x22
  4fc78e:	6a 01                	push   0x1
  4fc790:	50                   	push   eax
  4fc791:	68 00 a9 5a 00       	push   0x5aa900
  4fc796:	8d 4a ed             	lea    ecx,[edx-0x13]
  4fc799:	e8 02 1e 01 00       	call   0x50e5a0
  4fc79e:	83 c4 18             	add    esp,0x18
  4fc7a1:	ba 90 01 00 00       	mov    edx,0x190
  4fc7a6:	b9 94 02 00 00       	mov    ecx,0x294
  4fc7ab:	e8 40 a5 fd ff       	call   0x4d6cf0
  4fc7b0:	a1 10 bb 5b 06       	mov    eax,ds:0x65bbb10
  4fc7b5:	83 c4 04             	add    esp,0x4
  4fc7b8:	6a 01                	push   0x1
  4fc7ba:	68 8c 00 00 00       	push   0x8c
  4fc7bf:	68 e6 00 00 00       	push   0xe6
  4fc7c4:	68 f0 00 00 00       	push   0xf0
  4fc7c9:	ff 70 04             	push   DWORD PTR [eax+0x4]
  4fc7cc:	ff d3                	call   ebx
  4fc7ce:	83 c4 10             	add    esp,0x10
  4fc7d1:	ba 9f 01 00 00       	mov    edx,0x19f
  4fc7d6:	b9 53 02 00 00       	mov    ecx,0x253
  4fc7db:	50                   	push   eax
  4fc7dc:	68 14 a9 5a 00       	push   0x5aa914
  4fc7e1:	e8 ba 1d 01 00       	call   0x50e5a0
  4fc7e6:	a1 10 bb 5b 06       	mov    eax,ds:0x65bbb10
  4fc7eb:	83 c4 0c             	add    esp,0xc
  4fc7ee:	6a 01                	push   0x1
  4fc7f0:	68 8c 00 00 00       	push   0x8c
  4fc7f5:	68 e6 00 00 00       	push   0xe6
  4fc7fa:	68 f0 00 00 00       	push   0xf0
  4fc7ff:	ff 70 04             	push   DWORD PTR [eax+0x4]
  4fc802:	ff d3                	call   ebx
  4fc804:	83 c4 10             	add    esp,0x10
  4fc807:	ba c2 01 00 00       	mov    edx,0x1c2
  4fc80c:	b9 53 02 00 00       	mov    ecx,0x253
  4fc811:	50                   	push   eax
  4fc812:	68 28 a9 5a 00       	push   0x5aa928
  4fc817:	e8 84 1d 01 00       	call   0x50e5a0
  4fc81c:	a1 10 bb 5b 06       	mov    eax,ds:0x65bbb10
  4fc821:	83 c4 0c             	add    esp,0xc
  4fc824:	6a 01                	push   0x1
  4fc826:	68 8c 00 00 00       	push   0x8c
  4fc82b:	68 e6 00 00 00       	push   0xe6
  4fc830:	68 f0 00 00 00       	push   0xf0
  4fc835:	ff 70 04             	push   DWORD PTR [eax+0x4]
  4fc838:	ff d3                	call   ebx
  4fc83a:	83 c4 10             	add    esp,0x10
  4fc83d:	ba e5 01 00 00       	mov    edx,0x1e5
  4fc842:	50                   	push   eax
  4fc843:	68 3c a9 5a 00       	push   0x5aa93c
  4fc848:	8d 4a 6e             	lea    ecx,[edx+0x6e]
  4fc84b:	e8 50 1d 01 00       	call   0x50e5a0
  4fc850:	83 c4 0c             	add    esp,0xc
  4fc853:	ba cc 01 00 00       	mov    edx,0x1cc
  4fc858:	b9 0a 00 00 00       	mov    ecx,0xa
  4fc85d:	6a 00                	push   0x0
  4fc85f:	6a 04                	push   0x4
  4fc861:	68 16 c6 58 00       	push   0x58c616
  4fc866:	6a 50                	push   0x50
  4fc868:	68 cc 01 00 00       	push   0x1cc
  4fc86d:	e8 fe 99 01 00       	call   0x516270
  4fc872:	83 c4 14             	add    esp,0x14
  4fc875:	8d 7c 24 0c          	lea    edi,[esp+0xc]
  4fc879:	be d4 01 00 00       	mov    esi,0x1d4
  4fc87e:	66 90                	xchg   ax,ax
  4fc880:	a1 10 bb 5b 06       	mov    eax,ds:0x65bbb10
  4fc885:	68 aa 00 00 00       	push   0xaa
  4fc88a:	68 e8 00 00 00       	push   0xe8
  4fc88f:	68 ee 00 00 00       	push   0xee
  4fc894:	ff 70 04             	push   DWORD PTR [eax+0x4]
  4fc897:	ff d3                	call   ebx
  4fc899:	6a 01                	push   0x1
  4fc89b:	50                   	push   eax
  4fc89c:	ff 37                	push   DWORD PTR [edi]
  4fc89e:	8b d6                	mov    edx,esi
  4fc8a0:	b9 14 00 00 00       	mov    ecx,0x14
  4fc8a5:	e8 f6 1c 01 00       	call   0x50e5a0
  4fc8aa:	83 c6 0b             	add    esi,0xb
  4fc8ad:	8d 7f 04             	lea    edi,[edi+0x4]
  4fc8b0:	83 c4 1c             	add    esp,0x1c
  4fc8b3:	81 fe 16 02 00 00    	cmp    esi,0x216
  4fc8b9:	7c c5                	jl     0x4fc880
  4fc8bb:	8b 4c 24 24          	mov    ecx,DWORD PTR [esp+0x24]
  4fc8bf:	5f                   	pop    edi
  4fc8c0:	5e                   	pop    esi
  4fc8c1:	5b                   	pop    ebx
  4fc8c2:	33 cc                	xor    ecx,esp
  4fc8c4:	e8 e5 d7 08 00       	call   0x58a0ae
  4fc8c9:	8b e5                	mov    esp,ebp
  4fc8cb:	5d                   	pop    ebp
  4fc8cc:	c3                   	ret
  4fc8cd:	cc                   	int3
  4fc8ce:	cc                   	int3
  4fc8cf:	cc                   	int3
  4fc8d0:	55                   	push   ebp
  4fc8d1:	8b ec                	mov    ebp,esp
  4fc8d3:	83 ec 7c             	sub    esp,0x7c
  4fc8d6:	a1 0c 20 5e 00       	mov    eax,ds:0x5e200c
  4fc8db:	33 c5                	xor    eax,ebp
  4fc8dd:	89 45 fc             	mov    DWORD PTR [ebp-0x4],eax
  4fc8e0:	53                   	push   ebx
  4fc8e1:	56                   	push   esi
  4fc8e2:	bb e8 03 00 00       	mov    ebx,0x3e8
  4fc8e7:	89 55 84             	mov    DWORD PTR [ebp-0x7c],edx
  4fc8ea:	57                   	push   edi
  4fc8eb:	89 4d 88             	mov    DWORD PTR [ebp-0x78],ecx
  4fc8ee:	33 ff                	xor    edi,edi
  4fc8f0:	89 5d 8c             	mov    DWORD PTR [ebp-0x74],ebx
  4fc8f3:	be 2c 52 78 0a       	mov    esi,0xa78522c
  4fc8f8:	c7 05 5c ba 5b 06 01 	mov    DWORD PTR ds:0x65bba5c,0x1
  4fc8ff:	00 00 00 
  4fc902:	8a 06                	mov    al,BYTE PTR [esi]
  4fc904:	8d 7f 01             	lea    edi,[edi+0x1]
  4fc907:	81 c6 48 0c 00 00    	add    esi,0xc48
  4fc90d:	88 87 6f ef 80 0a    	mov    BYTE PTR [edi+0xa80ef6f],al
  4fc913:	81 fe 2c 76 7e 0a    	cmp    esi,0xa7e762c
  4fc919:	7c e7                	jl     0x4fc902
  4fc91b:	b9 5c 41 59 00       	mov    ecx,0x59415c
  4fc920:	e8 cb e7 00 00       	call   0x50b0f0
  4fc925:	e8 b6 fd ff ff       	call   0x4fc6e0
  4fc92a:	6a 5a                	push   0x5a
  4fc92c:	ba 3a 02 00 00       	mov    edx,0x23a
  4fc931:	b9 50 a9 5a 00       	mov    ecx,0x5aa950
  4fc936:	e8 45 60 01 00       	call   0x512980
  4fc93b:	83 c4 04             	add    esp,0x4
  4fc93e:	ba 3a 02 00 00       	mov    edx,0x23a
  4fc943:	b9 a0 a7 5a 00       	mov    ecx,0x5aa7a0
  4fc948:	6a 5a                	push   0x5a
  4fc94a:	e8 31 60 01 00       	call   0x512980
  4fc94f:	83 c4 04             	add    esp,0x4
  4fc952:	b9 64 a9 5a 00       	mov    ecx,0x5aa964
  4fc957:	e8 a4 f6 f0 ff       	call   0x40c000
  4fc95c:	8b 35 10 bb 5b 06    	mov    esi,DWORD PTR ds:0x65bbb10
  4fc962:	f6 06 02             	test   BYTE PTR [esi],0x2
  4fc965:	74 10                	je     0x4fc977
  4fc967:	56                   	push   esi
  4fc968:	ff 15 b4 c1 58 00    	call   DWORD PTR ds:0x58c1b4
  4fc96e:	8b 35 10 bb 5b 06    	mov    esi,DWORD PTR ds:0x65bbb10
  4fc974:	83 c4 04             	add    esp,0x4
  4fc977:	8b 46 10             	mov    eax,DWORD PTR [esi+0x10]
  4fc97a:	99                   	cdq
  4fc97b:	83 e2 03             	and    edx,0x3
  4fc97e:	03 c2                	add    eax,edx
  4fc980:	c1 f8 02             	sar    eax,0x2
  4fc983:	69 c8 6c 01 00 00    	imul   ecx,eax,0x16c
  4fc989:	f6 06 02             	test   BYTE PTR [esi],0x2
  4fc98c:	8b 46 14             	mov    eax,DWORD PTR [esi+0x14]
  4fc98f:	8b bc 01 70 0a 00 00 	mov    edi,DWORD PTR [ecx+eax*1+0xa70]
  4fc996:	74 10                	je     0x4fc9a8
  4fc998:	56                   	push   esi
  4fc999:	ff 15 b8 c1 58 00    	call   DWORD PTR ds:0x58c1b8
  4fc99f:	8b 35 10 bb 5b 06    	mov    esi,DWORD PTR ds:0x65bbb10
  4fc9a5:	83 c4 04             	add    esp,0x4
  4fc9a8:	6a 64                	push   0x64
  4fc9aa:	68 1c 02 00 00       	push   0x21c
  4fc9af:	68 f4 01 00 00       	push   0x1f4
  4fc9b4:	6a 32                	push   0x32
  4fc9b6:	6a 0a                	push   0xa
  4fc9b8:	6a 54                	push   0x54
  4fc9ba:	68 fc 00 00 00       	push   0xfc
  4fc9bf:	68 fc 00 00 00       	push   0xfc
  4fc9c4:	ff 76 04             	push   DWORD PTR [esi+0x4]
  4fc9c7:	8b 35 f8 c1 58 00    	mov    esi,DWORD PTR ds:0x58c1f8
  4fc9cd:	89 3d 5c f9 59 06    	mov    DWORD PTR ds:0x659f95c,edi
  4fc9d3:	ff d6                	call   esi
  4fc9d5:	83 c4 10             	add    esp,0x10
  4fc9d8:	ba 16 c6 58 00       	mov    edx,0x58c616
  4fc9dd:	8b c8                	mov    ecx,eax
  4fc9df:	e8 ac 2d fd ff       	call   0x4cf790
  4fc9e4:	a1 10 bb 5b 06       	mov    eax,ds:0x65bbb10
  4fc9e9:	83 c4 14             	add    esp,0x14
  4fc9ec:	6a 01                	push   0x1
  4fc9ee:	6a 00                	push   0x0
  4fc9f0:	68 16 c6 58 00       	push   0x58c616
  4fc9f5:	68 ff 00 00 00       	push   0xff
  4fc9fa:	68 ff 00 00 00       	push   0xff
  4fc9ff:	68 ff 00 00 00       	push   0xff
  4fca04:	ff 70 04             	push   DWORD PTR [eax+0x4]
  4fca07:	ff d6                	call   esi
  4fca09:	83 c4 10             	add    esp,0x10
  4fca0c:	8b c8                	mov    ecx,eax
  4fca0e:	e8 0d 2d fd ff       	call   0x4cf720
  4fca13:	83 c4 0c             	add    esp,0xc
  4fca16:	c7 05 9c 4a 35 06 01 	mov    DWORD PTR ds:0x6354a9c,0x1
  4fca1d:	00 00 00 
  4fca20:	ba 0f 00 00 00       	mov    edx,0xf
  4fca25:	c7 05 a0 4a 35 06 01 	mov    DWORD PTR ds:0x6354aa0,0x1
  4fca2c:	00 00 00 
  4fca2f:	68 78 a9 5a 00       	push   0x5aa978
  4fca34:	6a 35                	push   0x35
  4fca36:	8d 4a 33             	lea    ecx,[edx+0x33]
  4fca39:	e8 b2 30 fd ff       	call   0x4cfaf0
  4fca3e:	ba 0f 00 00 00       	mov    edx,0xf
  4fca43:	68 90 a9 5a 00       	push   0x5aa990
  4fca48:	6a 47                	push   0x47
  4fca4a:	8d 4a 41             	lea    ecx,[edx+0x41]
  4fca4d:	e8 9e 30 fd ff       	call   0x4cfaf0
  4fca52:	ba 0f 00 00 00       	mov    edx,0xf
  4fca57:	68 b0 a9 5a 00       	push   0x5aa9b0
  4fca5c:	6a 59                	push   0x59
  4fca5e:	8d 4a 44             	lea    ecx,[edx+0x44]
  4fca61:	e8 8a 30 fd ff       	call   0x4cfaf0
  4fca66:	ba 0f 00 00 00       	mov    edx,0xf
  4fca6b:	68 cc a9 5a 00       	push   0x5aa9cc
  4fca70:	6a 6b                	push   0x6b
  4fca72:	8d 4a 36             	lea    ecx,[edx+0x36]
  4fca75:	e8 76 30 fd ff       	call   0x4cfaf0
  4fca7a:	ba 0f 00 00 00       	mov    edx,0xf
  4fca7f:	68 e4 a9 5a 00       	push   0x5aa9e4
  4fca84:	6a 7d                	push   0x7d
  4fca86:	8d 4a 45             	lea    ecx,[edx+0x45]
  4fca89:	e8 62 30 fd ff       	call   0x4cfaf0
  4fca8e:	ba 0f 00 00 00       	mov    edx,0xf
  4fca93:	68 08 aa 5a 00       	push   0x5aaa08
  4fca98:	68 8f 00 00 00       	push   0x8f
  4fca9d:	8d 4a 48             	lea    ecx,[edx+0x48]
  4fcaa0:	e8 4b 30 fd ff       	call   0x4cfaf0
  4fcaa5:	ba 0f 00 00 00       	mov    edx,0xf
  4fcaaa:	68 2c aa 5a 00       	push   0x5aaa2c
  4fcaaf:	68 a5 00 00 00       	push   0xa5
  4fcab4:	8d 4a 32             	lea    ecx,[edx+0x32]
  4fcab7:	e8 34 30 fd ff       	call   0x4cfaf0
  4fcabc:	ba 0a 00 00 00       	mov    edx,0xa
  4fcac1:	68 c8 50 59 00       	push   0x5950c8
  4fcac6:	68 b3 01 00 00       	push   0x1b3
  4fcacb:	8d 4a 11             	lea    ecx,[edx+0x11]
  4fcace:	e8 1d 30 fd ff       	call   0x4cfaf0
  4fcad3:	83 c4 3c             	add    esp,0x3c
  4fcad6:	ba 58 aa 5a 00       	mov    edx,0x5aaa58
  4fcadb:	b9 9c aa 5a 00       	mov    ecx,0x5aaa9c
  4fcae0:	e8 ab ff f3 ff       	call   0x43ca90
  4fcae5:	83 c4 04             	add    esp,0x4
  4fcae8:	68 78 f9 58 00       	push   0x58f978
  4fcaed:	68 20 4e 5a 00       	push   0x5a4e20
  4fcaf2:	ff 15 78 c4 58 00    	call   DWORD PTR ds:0x58c478
  4fcaf8:	8b f8                	mov    edi,eax
  4fcafa:	8b 35 d8 c4 58 00    	mov    esi,DWORD PTR ds:0x58c4d8
  4fcb00:	57                   	push   edi
  4fcb01:	6a 01                	push   0x1
  4fcb03:	68 90 01 00 00       	push   0x190
  4fcb08:	68 20 4a 35 06       	push   0x6354a20
  4fcb0d:	ff d6                	call   esi
  4fcb0f:	57                   	push   edi
  4fcb10:	6a 01                	push   0x1
  4fcb12:	68 a0 5a 00 00       	push   0x5aa0
  4fcb17:	68 10 ef 34 06       	push   0x634ef10
  4fcb1c:	ff d6                	call   esi
  4fcb1e:	57                   	push   edi
  4fcb1f:	ff 15 b4 c4 58 00    	call   DWORD PTR ds:0x58c4b4
  4fcb25:	8b 75 84             	mov    esi,DWORD PTR [ebp-0x7c]
  4fcb28:	83 c4 2c             	add    esp,0x2c
  4fcb2b:	0f 1f 44 00 00       	nop    DWORD PTR [eax+eax*1+0x0]
  4fcb30:	83 7d 88 00          	cmp    DWORD PTR [ebp-0x78],0x0
  4fcb34:	75 15                	jne    0x4fcb4b
  4fcb36:	0f 10 05 b0 aa 5a 00 	movups xmm0,XMMWORD PTR ds:0x5aaab0
  4fcb3d:	0f 11 45 90          	movups XMMWORD PTR [ebp-0x70],xmm0
  4fcb41:	f3 0f 7e 05 c0 aa 5a 	movq   xmm0,QWORD PTR ds:0x5aaac0
  4fcb48:	00 
  4fcb49:	eb 5c                	jmp    0x4fcba7
  4fcb4b:	8b 45 84             	mov    eax,DWORD PTR [ebp-0x7c]
  4fcb4e:	85 c0                	test   eax,eax
  4fcb50:	74 3a                	je     0x4fcb8c
  4fcb52:	8b c8                	mov    ecx,eax
  4fcb54:	e8 57 72 fd ff       	call   0x4d3db0
  4fcb59:	8d 55 90             	lea    edx,[ebp-0x70]
  4fcb5c:	2b d0                	sub    edx,eax
  4fcb5e:	66 90                	xchg   ax,ax
  4fcb60:	8a 08                	mov    cl,BYTE PTR [eax]
  4fcb62:	8d 40 01             	lea    eax,[eax+0x1]
  4fcb65:	88 4c 02 ff          	mov    BYTE PTR [edx+eax*1-0x1],cl
  4fcb69:	84 c9                	test   cl,cl
  4fcb6b:	75 f3                	jne    0x4fcb60
  4fcb6d:	8d 4d 90             	lea    ecx,[ebp-0x70]
  4fcb70:	8d 51 01             	lea    edx,[ecx+0x1]
  4fcb73:	8a 01                	mov    al,BYTE PTR [ecx]
  4fcb75:	41                   	inc    ecx
  4fcb76:	84 c0                	test   al,al
  4fcb78:	75 f9                	jne    0x4fcb73
  4fcb7a:	2b ca                	sub    ecx,edx
  4fcb7c:	83 f9 1a             	cmp    ecx,0x1a
  4fcb7f:	72 2b                	jb     0x4fcbac
  4fcb81:	66 c7 45 a8 2e 2e    	mov    WORD PTR [ebp-0x58],0x2e2e
  4fcb87:	88 45 aa             	mov    BYTE PTR [ebp-0x56],al
  4fcb8a:	eb 20                	jmp    0x4fcbac
  4fcb8c:	0f 10 05 c8 aa 5a 00 	movups xmm0,XMMWORD PTR ds:0x5aaac8
  4fcb93:	a0 e0 aa 5a 00       	mov    al,ds:0x5aaae0
  4fcb98:	88 45 a8             	mov    BYTE PTR [ebp-0x58],al
  4fcb9b:	0f 11 45 90          	movups XMMWORD PTR [ebp-0x70],xmm0
  4fcb9f:	f3 0f 7e 05 d8 aa 5a 	movq   xmm0,QWORD PTR ds:0x5aaad8
  4fcba6:	00 
  4fcba7:	66 0f d6 45 a0       	movq   QWORD PTR [ebp-0x60],xmm0
  4fcbac:	6a 28                	push   0x28
  4fcbae:	8d 45 90             	lea    eax,[ebp-0x70]
  4fcbb1:	ba 1e 00 00 00       	mov    edx,0x1e
  4fcbb6:	50                   	push   eax
  4fcbb7:	6a 32                	push   0x32
  4fcbb9:	68 e6 00 00 00       	push   0xe6
  4fcbbe:	b9 26 02 00 00       	mov    ecx,0x226
  4fcbc3:	e8 a8 92 01 00       	call   0x515e70
  4fcbc8:	a1 ec aa 5a 00       	mov    eax,ds:0x5aaaec
  4fcbcd:	83 c4 10             	add    esp,0x10
  4fcbd0:	f3 0f 7e 05 e4 aa 5a 	movq   xmm0,QWORD PTR ds:0x5aaae4
  4fcbd7:	00 
  4fcbd8:	89 45 98             	mov    DWORD PTR [ebp-0x68],eax
  4fcbdb:	a0 f0 aa 5a 00       	mov    al,ds:0x5aaaf0
  4fcbe0:	66 0f d6 45 90       	movq   QWORD PTR [ebp-0x70],xmm0
  4fcbe5:	88 45 9c             	mov    BYTE PTR [ebp-0x64],al
  4fcbe8:	81 fb e8 03 00 00    	cmp    ebx,0x3e8
  4fcbee:	0f 8f 27 01 00 00    	jg     0x4fcd1b
  4fcbf4:	0f 84 ec 00 00 00    	je     0x4fcce6
  4fcbfa:	83 fb 06             	cmp    ebx,0x6
  4fcbfd:	0f 87 18 01 00 00    	ja     0x4fcd1b
  4fcc03:	ff 24 9d bc cf 4f 00 	jmp    DWORD PTR [ebx*4+0x4fcfbc]
  4fcc0a:	8d 4d 90             	lea    ecx,[ebp-0x70]
  4fcc0d:	49                   	dec    ecx
  4fcc0e:	66 90                	xchg   ax,ax
  4fcc10:	8a 41 01             	mov    al,BYTE PTR [ecx+0x1]
  4fcc13:	8d 49 01             	lea    ecx,[ecx+0x1]
  4fcc16:	84 c0                	test   al,al
  4fcc18:	75 f6                	jne    0x4fcc10
  4fcc1a:	a1 b0 62 59 00       	mov    eax,ds:0x5962b0
  4fcc1f:	89 01                	mov    DWORD PTR [ecx],eax
  4fcc21:	66 a1 b4 62 59 00    	mov    ax,ds:0x5962b4
  4fcc27:	66 89 41 04          	mov    WORD PTR [ecx+0x4],ax
  4fcc2b:	e9 eb 00 00 00       	jmp    0x4fcd1b
  4fcc30:	8d 4d 90             	lea    ecx,[ebp-0x70]
  4fcc33:	49                   	dec    ecx
  4fcc34:	8a 41 01             	mov    al,BYTE PTR [ecx+0x1]
  4fcc37:	8d 49 01             	lea    ecx,[ecx+0x1]
  4fcc3a:	84 c0                	test   al,al
  4fcc3c:	75 f6                	jne    0x4fcc34
  4fcc3e:	a1 b8 62 59 00       	mov    eax,ds:0x5962b8
  4fcc43:	89 01                	mov    DWORD PTR [ecx],eax
  4fcc45:	66 a1 bc 62 59 00    	mov    ax,ds:0x5962bc
  4fcc4b:	66 89 41 04          	mov    WORD PTR [ecx+0x4],ax
  4fcc4f:	e9 c7 00 00 00       	jmp    0x4fcd1b
  4fcc54:	8d 4d 90             	lea    ecx,[ebp-0x70]
  4fcc57:	49                   	dec    ecx
  4fcc58:	8a 41 01             	mov    al,BYTE PTR [ecx+0x1]
  4fcc5b:	8d 49 01             	lea    ecx,[ecx+0x1]
  4fcc5e:	84 c0                	test   al,al
  4fcc60:	75 f6                	jne    0x4fcc58
  4fcc62:	a1 f4 aa 5a 00       	mov    eax,ds:0x5aaaf4
  4fcc67:	89 01                	mov    DWORD PTR [ecx],eax
  4fcc69:	a1 f8 aa 5a 00       	mov    eax,ds:0x5aaaf8
  4fcc6e:	89 41 04             	mov    DWORD PTR [ecx+0x4],eax
  4fcc71:	e9 a5 00 00 00       	jmp    0x4fcd1b
  4fcc76:	8d 4d 90             	lea    ecx,[ebp-0x70]
  4fcc79:	49                   	dec    ecx
  4fcc7a:	66 0f 1f 44 00 00    	nop    WORD PTR [eax+eax*1+0x0]
  4fcc80:	8a 41 01             	mov    al,BYTE PTR [ecx+0x1]
  4fcc83:	8d 49 01             	lea    ecx,[ecx+0x1]
  4fcc86:	84 c0                	test   al,al
  4fcc88:	75 f6                	jne    0x4fcc80
  4fcc8a:	a1 a8 62 59 00       	mov    eax,ds:0x5962a8
  4fcc8f:	89 01                	mov    DWORD PTR [ecx],eax
  4fcc91:	a0 ac 62 59 00       	mov    al,ds:0x5962ac
  4fcc96:	88 41 04             	mov    BYTE PTR [ecx+0x4],al
  4fcc99:	e9 7d 00 00 00       	jmp    0x4fcd1b
  4fcc9e:	8d 4d 90             	lea    ecx,[ebp-0x70]
  4fcca1:	49                   	dec    ecx
  4fcca2:	8a 41 01             	mov    al,BYTE PTR [ecx+0x1]
  4fcca5:	8d 49 01             	lea    ecx,[ecx+0x1]
  4fcca8:	84 c0                	test   al,al
  4fccaa:	75 f6                	jne    0x4fcca2
  4fccac:	a1 fc aa 5a 00       	mov    eax,ds:0x5aaafc
  4fccb1:	89 01                	mov    DWORD PTR [ecx],eax
  4fccb3:	a0 00 ab 5a 00       	mov    al,ds:0x5aab00
  4fccb8:	88 41 04             	mov    BYTE PTR [ecx+0x4],al
  4fccbb:	eb 5e                	jmp    0x4fcd1b
  4fccbd:	8d 4d 90             	lea    ecx,[ebp-0x70]
  4fccc0:	49                   	dec    ecx
  4fccc1:	8a 41 01             	mov    al,BYTE PTR [ecx+0x1]
  4fccc4:	8d 49 01             	lea    ecx,[ecx+0x1]
  4fccc7:	84 c0                	test   al,al
  4fccc9:	75 f6                	jne    0x4fccc1
  4fcccb:	a1 04 ab 5a 00       	mov    eax,ds:0x5aab04
  4fccd0:	89 01                	mov    DWORD PTR [ecx],eax
  4fccd2:	66 a1 08 ab 5a 00    	mov    ax,ds:0x5aab08
  4fccd8:	66 89 41 04          	mov    WORD PTR [ecx+0x4],ax
  4fccdc:	a0 0a ab 5a 00       	mov    al,ds:0x5aab0a
  4fcce1:	88 41 06             	mov    BYTE PTR [ecx+0x6],al
  4fcce4:	eb 35                	jmp    0x4fcd1b
  4fcce6:	8d 4d 90             	lea    ecx,[ebp-0x70]
  4fcce9:	49                   	dec    ecx
  4fccea:	66 0f 1f 44 00 00    	nop    WORD PTR [eax+eax*1+0x0]
  4fccf0:	8a 41 01             	mov    al,BYTE PTR [ecx+0x1]
  4fccf3:	8d 49 01             	lea    ecx,[ecx+0x1]
  4fccf6:	84 c0                	test   al,al
  4fccf8:	75 f6                	jne    0x4fccf0
  4fccfa:	a1 0c ab 5a 00       	mov    eax,ds:0x5aab0c
  4fccff:	89 01                	mov    DWORD PTR [ecx],eax
  4fcd01:	a1 10 ab 5a 00       	mov    eax,ds:0x5aab10
  4fcd06:	89 41 04             	mov    DWORD PTR [ecx+0x4],eax
  4fcd09:	a1 14 ab 5a 00       	mov    eax,ds:0x5aab14
  4fcd0e:	89 41 08             	mov    DWORD PTR [ecx+0x8],eax
  4fcd11:	66 a1 18 ab 5a 00    	mov    ax,ds:0x5aab18
  4fcd17:	66 89 41 0c          	mov    WORD PTR [ecx+0xc],ax
  4fcd1b:	a1 10 bb 5b 06       	mov    eax,ds:0x65bbb10
  4fcd20:	6a 01                	push   0x1
  4fcd22:	68 ff 00 00 00       	push   0xff
  4fcd27:	68 ff 00 00 00       	push   0xff
  4fcd2c:	68 ff 00 00 00       	push   0xff
  4fcd31:	ff 70 04             	push   DWORD PTR [eax+0x4]
  4fcd34:	ff 15 f8 c1 58 00    	call   DWORD PTR ds:0x58c1f8
  4fcd3a:	83 c4 10             	add    esp,0x10
  4fcd3d:	ba 3c 00 00 00       	mov    edx,0x3c
  4fcd42:	b9 30 02 00 00       	mov    ecx,0x230
  4fcd47:	50                   	push   eax
  4fcd48:	8d 45 90             	lea    eax,[ebp-0x70]
  4fcd4b:	50                   	push   eax
  4fcd4c:	e8 4f 18 01 00       	call   0x50e5a0
  4fcd51:	83 c4 0c             	add    esp,0xc
  4fcd54:	81 fb e9 03 00 00    	cmp    ebx,0x3e9
  4fcd5a:	0f 8d 16 01 00 00    	jge    0x4fce76
  4fcd60:	33 ff                	xor    edi,edi
  4fcd62:	8d 5f 01             	lea    ebx,[edi+0x1]
  4fcd65:	8b 4d 88             	mov    ecx,DWORD PTR [ebp-0x78]
  4fcd68:	33 c0                	xor    eax,eax
  4fcd6a:	2b c8                	sub    ecx,eax
  4fcd6c:	74 6c                	je     0x4fcdda
  4fcd6e:	83 e9 01             	sub    ecx,0x1
  4fcd71:	74 06                	je     0x4fcd79
  4fcd73:	85 f6                	test   esi,esi
  4fcd75:	74 11                	je     0x4fcd88
  4fcd77:	eb 79                	jmp    0x4fcdf2
  4fcd79:	83 ff 08             	cmp    edi,0x8
  4fcd7c:	7d 1a                	jge    0x4fcd98
  4fcd7e:	84 1d c2 52 91 05    	test   BYTE PTR ds:0x59152c2,bl
  4fcd84:	75 45                	jne    0x4fcdcb
  4fcd86:	33 f6                	xor    esi,esi
  4fcd88:	47                   	inc    edi
  4fcd89:	d1 c3                	rol    ebx,1
  4fcd8b:	83 ff 13             	cmp    edi,0x13
  4fcd8e:	7c d5                	jl     0x4fcd65
  4fcd90:	8b 5d 8c             	mov    ebx,DWORD PTR [ebp-0x74]
  4fcd93:	e9 e3 00 00 00       	jmp    0x4fce7b
  4fcd98:	33 c9                	xor    ecx,ecx
  4fcd9a:	83 ff 10             	cmp    edi,0x10
  4fcd9d:	0f 9c c1             	setl   cl
  4fcda0:	33 c0                	xor    eax,eax
  4fcda2:	83 ff 07             	cmp    edi,0x7
  4fcda5:	0f 9f c0             	setg   al
  4fcda8:	85 c8                	test   eax,ecx
  4fcdaa:	74 0d                	je     0x4fcdb9
  4fcdac:	8b c3                	mov    eax,ebx
  4fcdae:	c1 c8 08             	ror    eax,0x8
  4fcdb1:	84 05 c3 52 91 05    	test   BYTE PTR ds:0x59152c3,al
  4fcdb7:	eb cb                	jmp    0x4fcd84
  4fcdb9:	83 ff 0f             	cmp    edi,0xf
  4fcdbc:	7e c8                	jle    0x4fcd86
  4fcdbe:	8b c3                	mov    eax,ebx
  4fcdc0:	c1 c8 10             	ror    eax,0x10
  4fcdc3:	84 05 c4 52 91 05    	test   BYTE PTR ds:0x59152c4,al
  4fcdc9:	74 bb                	je     0x4fcd86
  4fcdcb:	8b 4d 8c             	mov    ecx,DWORD PTR [ebp-0x74]
  4fcdce:	be 01 00 00 00       	mov    esi,0x1
  4fcdd3:	e8 f8 1d f4 ff       	call   0x43ebd0
  4fcdd8:	eb 13                	jmp    0x4fcded
  4fcdda:	8b 55 8c             	mov    edx,DWORD PTR [ebp-0x74]
  4fcddd:	8b cf                	mov    ecx,edi
  4fcddf:	e8 fc 1f f4 ff       	call   0x43ede0
  4fcde4:	85 c0                	test   eax,eax
  4fcde6:	74 9e                	je     0x4fcd86
  4fcde8:	be 01 00 00 00       	mov    esi,0x1
  4fcded:	83 f8 08             	cmp    eax,0x8
  4fcdf0:	77 41                	ja     0x4fce33
  4fcdf2:	ff 24 85 d8 cf 4f 00 	jmp    DWORD PTR [eax*4+0x4fcfd8]
  4fcdf9:	b8 2d 00 00 00       	mov    eax,0x2d
  4fcdfe:	eb 38                	jmp    0x4fce38
  4fce00:	b8 3b 00 00 00       	mov    eax,0x3b
  4fce05:	eb 31                	jmp    0x4fce38
  4fce07:	b8 38 00 00 00       	mov    eax,0x38
  4fce0c:	eb 2a                	jmp    0x4fce38
  4fce0e:	b8 20 00 00 00       	mov    eax,0x20
  4fce13:	eb 23                	jmp    0x4fce38
  4fce15:	b8 c4 00 00 00       	mov    eax,0xc4
  4fce1a:	eb 1c                	jmp    0x4fce38
  4fce1c:	b8 0a 00 00 00       	mov    eax,0xa
  4fce21:	eb 15                	jmp    0x4fce38
  4fce23:	a1 10 bb 5b 06       	mov    eax,ds:0x65bbb10
  4fce28:	6a 00                	push   0x0
  4fce2a:	6a 00                	push   0x0
  4fce2c:	6a 14                	push   0x14
  4fce2e:	ff 70 04             	push   DWORD PTR [eax+0x4]
  4fce31:	eb 29                	jmp    0x4fce5c
  4fce33:	b8 02 00 00 00       	mov    eax,0x2
  4fce38:	8d 0c 40             	lea    ecx,[eax+eax*2]
  4fce3b:	0f b6 04 8d c8 0e 5c 	movzx  eax,BYTE PTR [ecx*4+0xa5c0ec8]
  4fce42:	0a 
  4fce43:	50                   	push   eax
  4fce44:	0f b6 04 8d c4 0e 5c 	movzx  eax,BYTE PTR [ecx*4+0xa5c0ec4]
  4fce4b:	0a 
  4fce4c:	50                   	push   eax
  4fce4d:	0f b6 04 8d c0 0e 5c 	movzx  eax,BYTE PTR [ecx*4+0xa5c0ec0]
  4fce54:	0a 
  4fce55:	50                   	push   eax
  4fce56:	ff 35 18 bd 5b 0a    	push   DWORD PTR ds:0xa5bbd18
  4fce5c:	ff 15 f8 c1 58 00    	call   DWORD PTR ds:0x58c1f8
  4fce62:	83 c4 10             	add    esp,0x10
  4fce65:	a3 68 10 61 0a       	mov    ds:0xa611068,eax
  4fce6a:	8b cf                	mov    ecx,edi
  4fce6c:	e8 2f f7 ff ff       	call   0x4fc5a0
  4fce71:	e9 12 ff ff ff       	jmp    0x4fcd88
  4fce76:	e8 65 f8 ff ff       	call   0x4fc6e0
  4fce7b:	c7 05 5c ba 5b 06 00 	mov    DWORD PTR ds:0x65bba5c,0x0
  4fce82:	00 00 00 
  4fce85:	e8 26 31 fd ff       	call   0x4cffb0
  4fce8a:	66 0f 1f 44 00 00    	nop    WORD PTR [eax+eax*1+0x0]
  4fce90:	e8 8b 42 fd ff       	call   0x4d1120
  4fce95:	83 f8 ff             	cmp    eax,0xffffffff
  4fce98:	74 f6                	je     0x4fce90
  4fce9a:	83 f8 64             	cmp    eax,0x64
  4fce9d:	7c 04                	jl     0x4fcea3
  4fce9f:	33 c9                	xor    ecx,ecx
  4fcea1:	eb 1f                	jmp    0x4fcec2
  4fcea3:	85 c0                	test   eax,eax
  4fcea5:	79 04                	jns    0x4fceab
  4fcea7:	33 c9                	xor    ecx,ecx
  4fcea9:	eb 17                	jmp    0x4fcec2
  4fceab:	69 c0 e8 00 00 00    	imul   eax,eax,0xe8
  4fceb1:	8b 88 d8 ef 34 06    	mov    ecx,DWORD PTR [eax+0x634efd8]
  4fceb7:	83 f9 53             	cmp    ecx,0x53
  4fceba:	0f 8f 81 00 00 00    	jg     0x4fcf41
  4fcec0:	74 72                	je     0x4fcf34
  4fcec2:	8d 41 bf             	lea    eax,[ecx-0x41]
  4fcec5:	83 f8 0f             	cmp    eax,0xf
  4fcec8:	77 13                	ja     0x4fcedd
  4fceca:	0f b6 80 10 d0 4f 00 	movzx  eax,BYTE PTR [eax+0x4fd010]
  4fced1:	ff 24 85 fc cf 4f 00 	jmp    DWORD PTR [eax*4+0x4fcffc]
  4fced8:	33 db                	xor    ebx,ebx
  4fceda:	89 5d 8c             	mov    DWORD PTR [ebp-0x74],ebx
  4fcedd:	83 f9 1b             	cmp    ecx,0x1b
  4fcee0:	0f 85 4a fc ff ff    	jne    0x4fcb30
  4fcee6:	33 d2                	xor    edx,edx
  4fcee8:	b9 2c 52 78 0a       	mov    ecx,0xa78522c
  4fceed:	0f 1f 00             	nop    DWORD PTR [eax]
  4fcef0:	8a 82 70 ef 80 0a    	mov    al,BYTE PTR [edx+0xa80ef70]
  4fcef6:	8d 52 01             	lea    edx,[edx+0x1]
  4fcef9:	88 01                	mov    BYTE PTR [ecx],al
  4fcefb:	81 c1 48 0c 00 00    	add    ecx,0xc48
  4fcf01:	81 f9 2c 76 7e 0a    	cmp    ecx,0xa7e762c
  4fcf07:	7c e7                	jl     0x4fcef0
  4fcf09:	e8 e2 ef f0 ff       	call   0x40bef0
  4fcf0e:	8b 4d fc             	mov    ecx,DWORD PTR [ebp-0x4]
  4fcf11:	5f                   	pop    edi
  4fcf12:	5e                   	pop    esi
  4fcf13:	33 cd                	xor    ecx,ebp
  4fcf15:	5b                   	pop    ebx
  4fcf16:	e8 93 d1 08 00       	call   0x58a0ae
  4fcf1b:	8b e5                	mov    esp,ebp
  4fcf1d:	5d                   	pop    ebp
  4fcf1e:	c3                   	ret
  4fcf1f:	bb 04 00 00 00       	mov    ebx,0x4
  4fcf24:	eb b4                	jmp    0x4fceda
  4fcf26:	bb 02 00 00 00       	mov    ebx,0x2
  4fcf2b:	eb ad                	jmp    0x4fceda
  4fcf2d:	bb e8 03 00 00       	mov    ebx,0x3e8
  4fcf32:	eb a6                	jmp    0x4fceda
  4fcf34:	bb 01 00 00 00       	mov    ebx,0x1
  4fcf39:	89 5d 8c             	mov    DWORD PTR [ebp-0x74],ebx
  4fcf3c:	e9 ef fb ff ff       	jmp    0x4fcb30
  4fcf41:	83 f9 54             	cmp    ecx,0x54
  4fcf44:	74 68                	je     0x4fcfae
  4fcf46:	83 f9 57             	cmp    ecx,0x57
  4fcf49:	74 56                	je     0x4fcfa1
  4fcf4b:	81 f9 23 04 00 00    	cmp    ecx,0x423
  4fcf51:	75 8a                	jne    0x4fcedd
  4fcf53:	b9 9c aa 5a 00       	mov    ecx,0x5aaa9c
  4fcf58:	e8 53 28 fe ff       	call   0x4df7b0
  4fcf5d:	68 f8 f1 58 00       	push   0x58f1f8
  4fcf62:	68 20 4e 5a 00       	push   0x5a4e20
  4fcf67:	ff 15 78 c4 58 00    	call   DWORD PTR ds:0x58c478
  4fcf6d:	8b f8                	mov    edi,eax
  4fcf6f:	57                   	push   edi
  4fcf70:	6a 01                	push   0x1
  4fcf72:	68 90 01 00 00       	push   0x190
  4fcf77:	68 20 4a 35 06       	push   0x6354a20
  4fcf7c:	ff 15 a8 c4 58 00    	call   DWORD PTR ds:0x58c4a8
  4fcf82:	57                   	push   edi
  4fcf83:	6a 01                	push   0x1
  4fcf85:	68 a0 5a 00 00       	push   0x5aa0
  4fcf8a:	68 10 ef 34 06       	push   0x634ef10
  4fcf8f:	ff 15 a8 c4 58 00    	call   DWORD PTR ds:0x58c4a8
  4fcf95:	57                   	push   edi
  4fcf96:	ff 15 b4 c4 58 00    	call   DWORD PTR ds:0x58c4b4
  4fcf9c:	e9 87 fb ff ff       	jmp    0x4fcb28
  4fcfa1:	bb 06 00 00 00       	mov    ebx,0x6
  4fcfa6:	89 5d 8c             	mov    DWORD PTR [ebp-0x74],ebx
  4fcfa9:	e9 82 fb ff ff       	jmp    0x4fcb30
  4fcfae:	bb 03 00 00 00       	mov    ebx,0x3
  4fcfb3:	89 5d 8c             	mov    DWORD PTR [ebp-0x74],ebx
  4fcfb6:	e9 75 fb ff ff       	jmp    0x4fcb30
  4fcfbb:	90                   	nop
