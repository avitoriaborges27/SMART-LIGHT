export const modeLabel={AUTO:'Automático',MANUAL:'Manual',OFF:'Desligado'};
export const canControl=(s,demo,connected)=>s.mode==='MANUAL'&&(demo||(connected&&s.online));
