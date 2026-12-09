t={x+y*1j for y,r in enumerate(open("inputs/day03_sample.in")) 
   for x,c in enumerate(r) if c=="#"}
p=q=0
for a in t:
 for b in t:
  if (d:=b-a).real>0 and d.imag>=0 and a+(v:=d*1j) in t and b+v in t:p+=d.imag==0;q+=1
print(p,q,sep="\n")