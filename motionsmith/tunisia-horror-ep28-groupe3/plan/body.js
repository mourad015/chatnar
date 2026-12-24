import * as Q from './wa21.js'; import * as A from './attar.js'; import * as N from './henna42.js'; import * as M from './wa2.js';
const TT=[c=>waScreen(c,2,2,{}),c=>lockScreen(c,1,1,{}),c=>bedroom(c,1,1,{}),c=>underDoor(c,1,1,{}),c=>handleMacro(c,1,1,{}),c=>Q.wardrobe(c,1,1,{}),c=>Q.hallGuard(c,1,1,{}),c=>Q.safsari(c,1,1,{eye:1}),c=>Q.bedChoice(c,1,1,{}),c=>Q.mumGive(c,1,1,{}),c=>friday(c,1,1,{}),c=>A.jadda(c,1,1,{}),c=>ots(c,1,1,x=>waScreen(x,2,2,{}),{}),c=>{c.save();roses(c,1080,1920);c.restore();},c=>N.mother(c,1,{}),c=>N.couscous(c,1,{})];
TT.forEach((f,i)=>S(i*2,(c,T,u)=>f(c)));
