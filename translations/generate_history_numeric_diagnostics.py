#!/usr/bin/env python3
"""Extract numeric-only debug message grammars from confirmed PE call paths."""
import csv,itertools,json,re
from pathlib import Path
root=Path(__file__).resolve().parent.parent
asm=(root/'build/analysis/windows-3891-native-full.asm').read_text(encoding='utf-8').splitlines()
ins=[]; positions={}
for line in asm:
 m=re.match(r'^\s+([0-9a-f]+):\s+((?:[0-9a-f]{2}\s+)+)\s*(.*)$',line)
 if m:
  address=int(m.group(1),16); positions[address]=len(ins);ins.append((address,m.group(3)))
with (root/'docs/evidence/settlement-formats-implemented-sites.tsv').open(encoding='utf-8',newline='') as f:
 sites=list(csv.DictReader(f,delimiter='\t'))
with (root/'docs/evidence/20261203-direct-debug-numeric-sites.tsv').open(encoding='utf-8',newline='') as f:
 sites.extend(csv.DictReader(f,delimiter='\t'))
with (root/'docs/evidence/settlement-formats-classification.tsv').open(encoding='utf-8',newline='') as f:
 classes={r['string_va'].lower():r for r in csv.DictReader(f,delimiter='\t') if r['category']=='message_debug'}
targets={}
for path in sorted((root/'translations/messages_embedded').glob('formats*.zh-CN.tsv')):
 for line in path.read_text(encoding='utf8').splitlines():
  if not line or line.startswith('#'):continue
  fields=line.split('\t',1)
  if len(fields)==2:targets[fields[0].lower()]=fields[1]
placeholder=re.compile(r'%(?:\.\d+)?l?[diuf]')
def display(fmt,wrapped,negative):
 tokens=[]
 def sub(m):
  index=len(tokens)
  sentinel=str(71812300000+index*111111)
  if m.group(0).endswith('f'):sentinel+='.42'
  if negative[index]:sentinel='-'+sentinel
  tokens.append(sentinel);return sentinel
 text=placeholder.sub(sub,fmt.replace('%%','%'))
 if wrapped:text='? '+text
 capital=True; chars=[]
 for i,ch in enumerate(text):
  if capital:
   if 'a'<=ch<='z':ch=ch.upper()
   capital=ch in '#!+?:&,=_()1234567890 '
  chars.append(ch)
  if ch in '.!:?':capital=not(ch=='.' and i+1<len(text) and text[i+1] in '0123456789')
 text=''.join(chars)
 out=[];i=0
 while i<len(text):
  if i>1 and text[i]==' ' and text[i-1]==' ':i+=1
  if i==len(text):break
  if not ((i==0 and text[i] in '!#&+:=>?_') or text[i]=='@'):out.append(text[i])
  i+=1
 text=''.join(out)
 for i,sentinel in enumerate(tokens):text=text.replace(sentinel,'{'+str(i)+'}')
 return text,len(tokens)
def target(fmt):
 n=0
 def sub(m):
  nonlocal n
  value='{'+str(n)+'}';n+=1;return value
 return placeholder.sub(sub,fmt.replace('%%','%')),n
forms={}; ledger=[]
for site in sites:
 row=classes.get(site['format_va'].lower())
 if site['parameter_domains']!='numeric':continue
 if row:fmt=row['source'];translation=row['target']
 elif site['category'] in ('message_debug','message_numeric') and site['format_va'].lower() in targets:
  fmt=site['format'];translation=targets[site['format_va'].lower()]
 else:continue
 # Pure scalar output is a native fragment, not a complete diagnostic.
 if not placeholder.sub('',fmt).strip():continue
 if '%s' in fmt or not placeholder.search(fmt):continue
 address=int(site['callsite'],16)
 # The formatter's buffer is displayed after a second diagnostic or by a
 # backwards branch into the shared inline wrapper, respectively.
 proven_wrapped={0x45aa1b,0x45ac07,0x462a4e}
 start=positions[address];look=ins[start+1:start+90]
 calls=[(j,text) for j,(_,text) in enumerate(look) if re.search(r'\bcall\s+(?:0x4010d0|0x5010c0|0x501060|0x4f6510)\b',text)]
 if not calls:continue
 j,first=calls[0];wrapped=True if address in proven_wrapped else None
 if '0x5010c0' in first or '0x501060' in first:wrapped=True
 elif '0x4f6510' in first:wrapped=False
 elif '0x4010d0' in first and any('push   0x5aad9c' in text for _,text in look[:j]):
  if len(calls)>1 and '0x4f6510' in calls[1][1]:wrapped=True
 if wrapped is None:continue
 conversions=placeholder.findall(fmt.replace('%%','%'))
 out,n=target(translation)
 if not wrapped and fmt[0] in '!#&+:=>?_' and out and out[0] in '!#&+:=>?_':out=out[1:]
 if wrapped:out=' '+out
 sign_choices=[(False,True) if conv.endswith(('d','i','f')) else (False,) for conv in conversions]
 for negative in itertools.product(*sign_choices):
  source,count=display(fmt,wrapped,negative)
  key=(source,'V'*count)
  forms[key]=out;ledger.append((site['callsite'],site['format_va'],'wrapped' if wrapped else 'direct',source,out))
inc='// Numeric-only diagnostics recovered from actual formatter-to-message paths.\n'
for (source,slots),out in sorted(forms.items()):
 inc+='{' + ','.join((json.dumps(source,ensure_ascii=False),json.dumps(slots),"'h'",json.dumps(''.join(map(str,range(len(slots))))),json.dumps('message.history.numeric-diagnostic'))) + '},\n'
(root/'modules/adapter/windows_message_history_numeric_diagnostics.inc').write_text(inc,encoding='utf8')
(root/'translations/messages_embedded/values.message-history-numeric-diagnostics.zh-CN.tsv').write_text('# Confirmed numeric debug formatter paths.\n'+''.join('message.history.numeric-diagnostic\t'+source+'\t'+out+'\n' for (source,_),out in sorted(forms.items())),encoding='utf8')
with (root/'docs/evidence/20261203-history-numeric-diagnostics.tsv').open('w',encoding='utf8',newline='') as f:
 w=csv.writer(f,delimiter='\t',lineterminator='\n');w.writerow(['callsite','legacy_format_va','path','history_source','translation']);w.writerows(ledger)
print(f'{len(forms)} unique numeric forms from {len(ledger)} confirmed call paths')
