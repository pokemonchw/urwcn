
/home/lulika/.local/share/Steam/steamapps/common/UnRealWorld/urw.exe:     file format pei-i386


Disassembly of section .text:

00490181 <.text+0x8f181>:
  490181:	8b 0d 9c 1c 6d 0a    	mov    ecx,DWORD PTR ds:0xa6d1c9c
  490187:	8b d7                	mov    edx,edi
  490189:	6a 01                	push   0x1
  49018b:	e8 40 e2 ff ff       	call   0x48e3d0
  490190:	8d 95 58 fe ff ff    	lea    edx,[ebp-0x1a8]
  490196:	83 c4 04             	add    esp,0x4
  490199:	2b d0                	sub    edx,eax
  49019b:	0f 1f 44 00 00       	nop    DWORD PTR [eax+eax*1+0x0]
  4901a0:	8a 08                	mov    cl,BYTE PTR [eax]
  4901a2:	8d 40 01             	lea    eax,[eax+0x1]
  4901a5:	88 4c 02 ff          	mov    BYTE PTR [edx+eax*1-0x1],cl
  4901a9:	84 c9                	test   cl,cl
  4901ab:	75 f3                	jne    0x4901a0
  4901ad:	a1 10 bb 5b 06       	mov    eax,ds:0x65bbb10
  4901b2:	8b 35 c8 9b 5a 06    	mov    esi,DWORD PTR ds:0x65a9bc8
  4901b8:	8b 1d f8 c1 58 00    	mov    ebx,DWORD PTR ds:0x58c1f8
  4901be:	83 c6 0a             	add    esi,0xa
  4901c1:	6a 54                	push   0x54
  4901c3:	68 fc 00 00 00       	push   0xfc
  4901c8:	68 fc 00 00 00       	push   0xfc
  4901cd:	ff 70 04             	push   DWORD PTR [eax+0x4]
  4901d0:	ff d3                	call   ebx
  4901d2:	8b 0d c4 9b 5a 06    	mov    ecx,DWORD PTR ds:0x65a9bc4
  4901d8:	8b d6                	mov    edx,esi
  4901da:	6a 01                	push   0x1
  4901dc:	50                   	push   eax
  4901dd:	8d 85 88 fd ff ff    	lea    eax,[ebp-0x278]
  4901e3:	50                   	push   eax
  4901e4:	ff 35 cc 9b 5a 06    	push   DWORD PTR ds:0x65a9bcc
  4901ea:	e8 21 e7 07 00       	call   0x50e910
  4901ef:	8d 8d 58 fe ff ff    	lea    ecx,[ebp-0x1a8]
  4901f5:	83 c4 20             	add    esp,0x20
  4901f8:	8d 51 01             	lea    edx,[ecx+0x1]
  4901fb:	0f 1f 44 00 00       	nop    DWORD PTR [eax+eax*1+0x0]
  490200:	8a 01                	mov    al,BYTE PTR [ecx]
  490202:	41                   	inc    ecx
  490203:	84 c0                	test   al,al
  490205:	75 f9                	jne    0x490200
  490207:	2b ca                	sub    ecx,edx
  490209:	74 6d                	je     0x490278
  49020b:	8d 85 58 fe ff ff    	lea    eax,[ebp-0x1a8]
  490211:	50                   	push   eax
  490212:	8d 85 28 ff ff ff    	lea    eax,[ebp-0xd8]
  490218:	68 58 d5 59 00       	push   0x59d558
  49021d:	50                   	push   eax
  49021e:	e8 ad 0e f7 ff       	call   0x4010d0
  490223:	a1 10 bb 5b 06       	mov    eax,ds:0x65bbb10
  490228:	83 c4 0c             	add    esp,0xc
  49022b:	68 ab 00 00 00       	push   0xab
  490230:	68 ab 00 00 00       	push   0xab
  490235:	68 ab 00 00 00       	push   0xab
  49023a:	ff 70 04             	push   DWORD PTR [eax+0x4]
  49023d:	ff d3                	call   ebx
  49023f:	66 0f 6e 05 bc 6a 5e 	movd   xmm0,DWORD PTR ds:0x5e6abc
  490246:	00 
  490247:	8b d6                	mov    edx,esi
  490249:	8b 0d c4 9b 5a 06    	mov    ecx,DWORD PTR ds:0x65a9bc4
  49024f:	0f 5b c0             	cvtdq2ps xmm0,xmm0
  490252:	6a 00                	push   0x0
  490254:	50                   	push   eax
  490255:	8d 85 28 ff ff ff    	lea    eax,[ebp-0xd8]
  49025b:	50                   	push   eax
  49025c:	ff 35 cc 9b 5a 06    	push   DWORD PTR ds:0x65a9bcc
  490262:	f3 0f 59 05 e0 d6 5d 	mulss  xmm0,DWORD PTR ds:0x5dd6e0
  490269:	00 
  49026a:	f3 0f 2c c0          	cvttss2si eax,xmm0
  49026e:	2b d0                	sub    edx,eax
  490270:	e8 9b e6 07 00       	call   0x50e910
  490275:	83 c4 20             	add    esp,0x20
