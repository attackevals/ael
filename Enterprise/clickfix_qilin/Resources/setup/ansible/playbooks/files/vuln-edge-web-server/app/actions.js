'use server';

export async function serverAction(formData) {
  const name = formData.get('name');
  return { message: `Welcome to the organization's portal, ${name}!` };
}
