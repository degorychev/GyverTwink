void switchEff() {
  ensureOrder();
  curEff=order[0];
  if(shuffled && !--cycleLeft) orderSize=0;
  else {
    memmove(order,order+1,orderSize-1);
    order[orderSize-1]=curEff;
  }
}
