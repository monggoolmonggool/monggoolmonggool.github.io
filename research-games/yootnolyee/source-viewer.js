'use strict';

function createYootNolYeeSourceViewer(noteText=''){
  return createGameSourceViewer('yootnolyee','YootNolYee',yootNolYeeSourceFiles,noteText,'Started after Fall 2023');
}

function createBrossSourceViewer(noteText=''){
  return createGameSourceViewer('bross','Bross',brossSourceFiles,noteText,'Fall 2023');
}

function createGameSourceViewer(slug,title,files,noteText,date){
  const section=block('section','yoot-source');
  section.setAttribute('aria-label',title);
  if(date)section.append(block('p','meta yoot-source-date',date));
  const launch=block('p','yoot-source-play');
  const play=node('a','Play '+title);
  const playPath='research-games/'+slug+'/play/';
  play.href=location.protocol==='file:'?'https://monggoolmonggool.github.io/'+playPath:playPath;
  launch.append(play);
  section.append(launch);
  const note=block('div','yoot-source-note');
  if(noteText.trim())note.append(render({text:noteText,markdown:true}));
  section.append(note);
  const heading=node('h2','C++ Source Code');
  section.append(heading);

  const tools=block('div','yoot-source-tools');
  const pick=block('label','yoot-source-pick','File');
  const select=node('select');
  for(const file of files){
    const option=node('option',file.name);
    option.value=file.name;
    select.append(option);
  }
  select.value='main.cpp';
  pick.append(select);
  const links=block('div','yoot-source-links');
  const github=node('a','View on GitHub');
  github.href='https://github.com/monggoolmonggool/monggoolmonggool.github.io/tree/main/research-games/'+slug+'/source';
  github.target='_blank';
  github.rel='noopener noreferrer';
  const download=node('a','Download original');
  links.append(github,download);
  tools.append(pick,links);

  const frame=block('pre','yoot-source-code');
  frame.tabIndex=0;
  const code=node('code');
  frame.append(code);
  function showFile(){
    const file=files.find(item=>item.name===select.value);
    if(!file)return;
    code.textContent=file.text;
    frame.setAttribute('aria-label',file.name);
    frame.scrollTop=0;
    frame.scrollLeft=0;
    download.href='research-games/'+slug+'/source/'+encodeURIComponent(file.name);
    download.download=file.name;
  }
  select.addEventListener('change',showFile);
  showFile();
  section.append(tools,frame);
  return section;
}
