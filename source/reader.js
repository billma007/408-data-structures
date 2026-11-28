const sidebar = document.querySelector('.sidebar');
if (sidebar && matchMedia('(max-width: 48rem)').matches) sidebar.open = false;

for (const table of document.querySelectorAll('.prose > table')) {
  const wrapper = document.createElement('div');
  wrapper.className = 'table-wrap';
  table.replaceWith(wrapper);
  wrapper.append(table);
}

if (navigator.clipboard?.writeText) {
  for (const figure of document.querySelectorAll('figure.highlight')) {
    const code = figure.querySelector('.code pre');
    if (!code) continue;
    const block = document.createElement('div');
    block.className = 'code-block';
    figure.replaceWith(block);
    block.append(figure);
    const button = document.createElement('button');
    button.className = 'copy';
    button.type = 'button';
    button.textContent = '复制代码';
    button.setAttribute('aria-live', 'polite');
    let reset;
    button.addEventListener('click', async () => {
      clearTimeout(reset);
      try {
        await navigator.clipboard.writeText(code.innerText);
        button.textContent = '已复制';
      } catch {
        button.textContent = '请选中代码复制';
      }
      reset = setTimeout(() => { button.textContent = '复制代码'; }, 2000);
    });
    block.prepend(button);
  }
}
